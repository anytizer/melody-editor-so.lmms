/**
 * MelodyEditorView.h
 *
 * Copyright (c) 2026 Bimal Poudel <anytizer@users.noreply.github.com>
 * Copyright (c) 2026 Alex <allejok96@users.noreply.github.com>
 */

#pragma once

#include <QPushButton>

#include "ToolPluginView.h"

#include "MelodyEditorTextArea.h"

namespace lmms
{
	class BoolModel;
	class MidiClip;
	class MelodyEditor;
}

namespace lmms::gui
{
	using lmms::gui::melodyeditor::MelodyEditorTextArea;

	class ConnectButton;

	class MelodyEditorView : public ToolPluginView
	{
		private:
			Q_OBJECT

			MelodyEditor* m_plugin;
			MelodyEditorTextArea* textArea;

		public:
			MelodyEditorView(MelodyEditor* plugin);
			
		public slots:
			void openNotationsFileSelector();

			void formatNotes();
			QString getSelectedNotations();
		
		protected:
			void keyPressEvent(QKeyEvent* event) override;

		private:
			ConnectButton* m_connectButton;
			QPushButton* m_writeButton;
	};


	class ConnectButton : public QPushButton
	{
		Q_OBJECT
	public:
		ConnectButton(QWidget* parent, MelodyEditor* plugin);

	protected:
		void mousePressEvent(QMouseEvent* event) override;
		void mouseMoveEvent(QMouseEvent* event) override;
		void mouseReleaseEvent(QMouseEvent* event) override;

	private:
		void beginDragDrop();

		MelodyEditor* m_plugin;
		QPoint m_dragStart;
	};

} // namespace lmms::gui
