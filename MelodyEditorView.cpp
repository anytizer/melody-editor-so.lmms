/**
 * MelodyEditorView.cpp
 *
 * Copyright (c) 2026 Bimal Poudel <anytizer@users.noreply.github.com>
 * Copyright (c) 2026 Alex <allejok96@users.noreply.github.com>
 */

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QDomDocument>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QDir>
#include <QFileSystemWatcher>
#include <QLabel>
#include <QTextStream>
#include <QEvent>
#include <QPlainTextEdit>
#include <QSplitter>
#include <QColor>
#include <QPointer>
#include <QSlider>

#include "DataFile.h"
#include "MelodyEditorVersion.h" // generated file
#include "MelodyEditor.h"
#include "MelodyEditorView.h"
#include "MelodyEditorTextArea.h"
#include "src/includes/NotationsFormatter.h"
#include "src/includes/Utilities.h"

#include "ComboBox.h"
#include "FileDialog.h"
#include "PatternStore.h"
#include "Song.h"
#include "StringPairDrag.h"
#include "GuiApplication.h"

using lmms::gui::melodyeditor::MelodyEditorTextArea;
using lmms::melodyeditor::MIN_FONTSIZE;
using lmms::melodyeditor::MAX_FONTSIZE;
using namespace lmms::melodyeditor;

namespace lmms::gui
{

	MelodyEditorView::MelodyEditorView(MelodyEditor* plugin)
		: ToolPluginView(plugin),
		m_plugin(plugin)
	{
		int buttonHeight = 32;

		QString version = QString("%1 - %2").arg(MelodyEditorStrings::name).arg(MELODYEDITOR_VERSION);
		this->setWindowTitle(version); // "Melody Editor (Text Based)" // optional | overrides
		this->setAcceptDrops(true);
		this->setMinimumSize(600, 400);

		this->textArea = new MelodyEditorTextArea();
		this->textArea->setDocument(m_plugin->m_document);
		connect(textArea, &MelodyEditorTextArea::fileDropped, m_plugin, &MelodyEditor::loadFile);
		connect(textArea, &MelodyEditorTextArea::doubleClicked, this, &MelodyEditorView::openNotationsFileSelector);

		// font size scaling by a slider
		QSlider* zoomSlider = new QSlider(Qt::Horizontal);
		zoomSlider->setTickInterval(1);
		zoomSlider->setTickPosition(QSlider::TicksBothSides);
		zoomSlider->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
		zoomSlider->setFixedHeight(24);
		zoomSlider->setRange(MIN_FONTSIZE, MAX_FONTSIZE);
		zoomSlider->setValue(14);
		//zoomSlider->setTickPosition(QSlider::TicksBelow);
		connect(zoomSlider, &QSlider::valueChanged, this, [this](int value){
			// zoom is also controlled with Ctrl+Wheel
			QFont font = textArea->font();
			font.setPointSize(std::clamp(value, MIN_FONTSIZE, MAX_FONTSIZE));
			textArea->setFont(font);
			textArea->update();
		});

		auto languageLabel = new QLabel("Notation system:", this);
		auto languageBox = new ComboBox(this, "Select Notation System");
		languageBox->setModel(m_plugin->m_parserModel);

		auto errorBox(new QPlainTextEdit(this));
		errorBox->setDocument(m_plugin->m_log);
		errorBox->setReadOnly(true);
		// errorBox->setDisabled(true);
		QPalette p = errorBox->palette();
		//p.setColor(QPalette::Base, Qt::black);
		p.setColor(QPalette::Text, QColor("#e895c1"));
		errorBox->setPalette(p);

		m_connectButton = new ConnectButton(this, m_plugin);
		m_connectButton->setFixedHeight(buttonHeight);
		m_connectButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

		m_writeButton = new QPushButton("Live coding", this);
		m_writeButton->setToolTip("Automatically write notes to clip");
		m_writeButton->setFixedHeight(buttonHeight);
		m_writeButton->setCheckable(true);
		m_writeButton->setChecked(m_plugin->m_liveCodingModel->value());
		m_writeButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
		m_writeButton->setStyleSheet("QPushButton:checked { background-color: #276a90; border-style: inset; }");
		// Use clicked instead of toggled, to only react to the user and not to setChecked()
		connect(m_writeButton, &QPushButton::clicked, m_plugin, [this](bool checked){
			m_plugin->m_liveCodingModel->setValue(checked);
			// Also parse immediately when turned on (does nothing when turned off)
			m_plugin->parse();
		});

		auto openButton = new QPushButton("Open", this);
		openButton->setToolTip("Open melody notations");
		openButton->setFixedHeight(buttonHeight);
		openButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
		connect(openButton, &QPushButton::clicked, this, &MelodyEditorView::openNotationsFileSelector);

		auto formatButton = new QPushButton("Format", this);
		formatButton->setToolTip("Reformat notations to become Printer-Friendly");
		formatButton->setFixedHeight(buttonHeight);
		formatButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
		connect(formatButton, &QPushButton::clicked, this, &MelodyEditorView::formatNotes);

		// Code deprecated: Rather follow file drop-ins.
		// auto loadButton = new QPushButton("Import", this);
		// loadButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
		// loadButton->setToolTip("Import notes into Piano-Roll");
		// // connect(loadButton, &QPushButton::clicked, m_plugin, &MelodyEditorView::setClipFromPianoRoll);
		// //connect(loadButton, &QPushButton::clicked, m_plugin, &MelodyEditor::importFromClip);
		// connect(loadButton, &QPushButton::clicked, m_plugin, &MelodyEditor::parse);
		
		auto updateButtons = [this](MidiClip* clip){
			bool hasClip = clip != nullptr;
			m_connectButton->setText(hasClip ? "Connected" : "Drag to track");
			m_connectButton->setToolTip(hasClip
				? "Drag this to a track to connect it to another clip"
				: "Drag this to a track to connect it to a clip");
			m_connectButton->setStyleSheet(hasClip
				? ""
				: "QPushButton { background-color: #276a90; border-style: inset; }");
			m_writeButton->setChecked(m_plugin->m_liveCodingModel->value());
		};
		// The receiver must not be `this`, because Plugin::createView() calls setModel() which
		// disconnects all signals going from the plugin to this widget
		connect(m_plugin, &MelodyEditor::clipChanged, m_connectButton, updateButtons);
		updateButtons(m_plugin->midiClip());

		auto mainLayout = new QVBoxLayout(this);
		auto sliderLayout = new QHBoxLayout(nullptr);
		auto languageLayout = new QHBoxLayout(nullptr);
		auto splitter = new QSplitter(Qt::Vertical, this);
		auto buttonLayout = new QHBoxLayout(nullptr);
		splitter->addWidget(textArea);
		splitter->addWidget(errorBox);
		splitter->setStretchFactor(0,20);
		splitter->setStretchFactor(1,1);
		sliderLayout->addWidget(zoomSlider);
		languageLayout->addWidget(languageLabel);
		languageLayout->addWidget(languageBox);
		buttonLayout->addWidget(m_writeButton);
		buttonLayout->addWidget(openButton);
		buttonLayout->addWidget(formatButton);
		//buttonLayout->addWidget(loadButton);
		buttonLayout->addWidget(m_connectButton);
		mainLayout->addLayout(sliderLayout);
		mainLayout->addLayout(languageLayout);
		mainLayout->addWidget(splitter);
		mainLayout->addLayout(buttonLayout);
		this->setLayout(mainLayout);
		
		//this->hide();
		QWidget* pw = parentWidget();
		if (pw!=nullptr)
		{
			pw->hide(); // default hidden

			Qt::WindowFlags flags = pw->windowFlags();
			//flags |= Qt::MSWindowsFixedSizeDialogHint;
			flags |= Qt::WindowMaximizeButtonHint;
			flags |= Qt::WindowStaysOnTopHint;
			pw->setWindowFlags(flags);

			pw->adjustSize();
		}
	}

	void MelodyEditorView::openNotationsFileSelector()
	{
		FileDialog ofd(this, "Open melody notations", "", "Melody Notations (*.txt *.abc *.alda)");

		ofd.setFileMode(FileDialog::ExistingFiles);
		if(ofd.exec() == QDialog::Accepted && !ofd.selectedFiles().isEmpty())
		{
			auto filename = ofd.selectedFiles()[0];
			m_plugin->loadFile(filename);
		}
	}

	/**
	 * Confirm and format notes.
	 */
	void MelodyEditorView::formatNotes()
	{
		const auto result = QMessageBox::question(
        	this,
			"Format Notes",
			"Are you sure to format the notes?\nYou will lose the current formatting.",
			QMessageBox::Yes | QMessageBox::No,
			QMessageBox::No
		);

		if (result != QMessageBox::Yes) return;
		
		bool keepSpecialComments = true; // lines starting with: #! (note: !)
		
		QString notations = m_plugin->m_document->toPlainText();
		NotationsFormatter* nf = new NotationsFormatter();
		notations = nf->format(notations, keepSpecialComments);

		m_plugin->m_document->setPlainText(notations);
	}

	QString MelodyEditorView::getSelectedNotations()
	{
		QString notations = "";
		QTextCursor cursor = textArea->textCursor();

		if(cursor.hasSelection())
		{
			notations = cursor.selectedText();
			notations.replace(QChar::ParagraphSeparator, "\n");
		}
		else
		{
			notations = textArea->toPlainText();
		}

		return notations;
	}

	void MelodyEditorView::keyPressEvent(QKeyEvent* event)
	{
		auto key = event->key();
		if(event->modifiers() == Qt::ControlModifier)
		{
			if(key == Qt::Key_P || key == Qt::Key_Space)
			{
				QString notations = this->getSelectedNotations();
				m_plugin->parseNotations(notations);
				return;
			}
		}
	}




ConnectButton::ConnectButton(QWidget* parent, MelodyEditor* plugin)
	: QPushButton(parent)
	, m_plugin(plugin)
{
}



void ConnectButton::mousePressEvent(QMouseEvent* event)
{
	if (event->button() == Qt::LeftButton) { m_dragStart = event->pos(); }
	QPushButton::mousePressEvent(event);

}



void ConnectButton::mouseMoveEvent(QMouseEvent* event)
{
	if (!(event->buttons() & Qt::LeftButton)) { return; }
	if (m_dragStart.isNull() || (event->pos() - m_dragStart).manhattanLength() < 10) { return; }
	beginDragDrop();
}



void ConnectButton::mouseReleaseEvent(QMouseEvent* event)
{
	m_dragStart = {};
	QPushButton::mouseReleaseEvent(event);
}



void ConnectButton::beginDragDrop()
{
	// Create empty clip clipboard data
	// (Copied from ClipView)
	DataFile dataFile( DataFile::Type::DragNDropData );
	QDomElement clipParent = dataFile.createElement("clips");
	QDomElement clipElement = dataFile.createElement("clip");
	clipElement.setAttribute( "trackIndex", 0 );
	clipElement.setAttribute( "trackType", static_cast<int>(Track::Type::Instrument));
	clipElement.setAttribute( "trackName", "MelodyEditor" );
	clipParent.appendChild( clipElement );
	dataFile.content().appendChild( clipParent );

	const auto trackContainers = std::vector<TrackContainer*>{
		Engine::getSong(),
		Engine::patternStore(),
	};

	// Go through all tracks in the project, connect a callback that will detect where the clip is dropped
	// Only remember the clip here, don't use it until the drop is finished: a new clip is not fully
	// constructed when clipAdded is emitted, and writing to a clip triggers dataChanged again.

	QPointer<Clip> droppedClip;
	std::vector<QMetaObject::Connection> connections;
	for (auto* trackContainer: trackContainers)
	{
		for (auto* track: trackContainer->tracks())
		{
			if (track->type() != Track::Type::Instrument) { continue; }

			connections.push_back(
				connect(track, &Track::clipAdded, this, [&droppedClip](Clip* clip) {
					droppedClip = clip;
				})
			);

			for (auto* clip: track->getClips())
			{
				connections.push_back(
					connect(clip, &Clip::dataChanged, this, [&droppedClip, clip]{
						droppedClip = clip;
					})
				);
			}
		}
	}

	QPixmap thumbnail = grab().scaled(128, 128, Qt::KeepAspectRatio, Qt::SmoothTransformation);

	// Will block here until dropped
	new StringPairDrag(
		QString("clip_%1").arg(static_cast<int>(Track::Type::Instrument)),
		dataFile.toString(),
		thumbnail,
		this
	);

	// Remove the callbacks
	for (auto& conn : connections)
	{
		disconnect(conn);
	}

	// The drag swallows the mouse release event, so reset the button manually
	m_dragStart = {};
	setDown(false);

	// Instrument tracks only contain MidiClips
	if (droppedClip) { m_plugin->setMidiClip(static_cast<MidiClip*>(droppedClip.data())); }
}

} // namespace lmms::gui
