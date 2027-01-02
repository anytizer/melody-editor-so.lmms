/**
 * SimpleParser.cpp
 *
 * Copyright (c) 2026 Bimal Poudel <anytizer@users.noreply.github.com>
 * Copyright (c) 2026 Alex <allejok96@users.noreply.github.com>
 */

#pragma once

#include "../../melodyeditor_export.h"

#include "SimpleParser.h"

#include <QList>
#include <QRegularExpression>
#include <QString>

#include "../includes/Utilities.h"
#include "lmms_export.h"
#include "MidiClip.h"
#include "Note.h"

namespace {

constexpr int DEFAULT_LENGTH = 48;
constexpr int DEFAULT_OCTAVE = 5;

constexpr auto OCTAVE_DOWN = ".";
constexpr auto OCTAVE_UP = "*";
constexpr auto STEP = "-";

static const QRegularExpression ALTERNATIVE_OCTAVE_UP("[º°’]");
static const QRegularExpression ALTERNATIVE_STEP("[_—–~ऽ]");

static const QRegularExpression CHORD_ATTRIBUTES("[- \t]*");
static const QRegularExpression NOTE_ATTRIBUTES("[#b]*[*.]*[- \t]*");
static const QRegularExpression REST_ATTRIBUTES("[- \t]*");
static const QRegularExpression UNTIL_END_OF_LINE("[^\\r\\n]+");

//! Convert letter to a relative key
int pianoKey(const char c)
{
	switch (c)
	{
	case 'C':
	case 'c':
		return 0;
	case 'D':
	case 'd':
		return 2;
	case 'E':
	case 'e':
		return 4;
	case 'F':
	case 'f':
		return 5;
	case 'G':
	case 'g':
		return 7;
	case 'A':
	case 'a':
		return 9;
	case 'B':
	case 'b':
		return 11;

	// German: https://en.wikipedia.org/wiki/Helmholtz_pitch_notation
	case 'H':
	case 'h':
		return 11;

	default:
		return -1;
	}
}

} // namespace

namespace lmms::melodyeditor {

void SimpleParser::parse(const QString& string)
{
	m_notes.clear();
	m_chord.clear();
	m_insideChord = false;
	m_timePos = 0;

	// Translate string from the selected dialect to English note names
	QString translated = string;
	for (const auto& [match, replacement] : m_dialect.replacements)
	{
		translated.replace(match, replacement);
	}

	// Some extra translations
	translated.replace(ALTERNATIVE_OCTAVE_UP, OCTAVE_UP)
		.replace(ALTERNATIVE_STEP, STEP)
		.replace("™", "#") // TradeMark => tivra ma => F#
		.replace("।", "|")
		.replace(QChar::ParagraphSeparator, "\n")
		.replace("\r", "\n");

	// temporarily strip non-ascii characters
	translated = translated.replace(QRegularExpression(QString("[^\\x00-\\x7F]")), "");

	QStringList lines = translated.split('\n');
	int lineNumber = 0;
	for (QString line : lines)
	{
		++lineNumber;
		if (line.startsWith('#')) continue;

		QRegularExpression re("\\s+"); // linear access
		QStringList words = line.split(re, Qt::SkipEmptyParts);
		int columnNumber = 0;
		for (QString word : words)
		{
			++columnNumber;

			// @todo handle conditions for 1/4, 1/3, 1/2 of chords
			if (word.contains(","))
			{
				int chunks = word.count(",") + 1;
				int NOTE_LENGTH = DEFAULT_LENGTH / chunks;

				int used = 0;
				QStringList notes = word.split(",");
				for (QString note : notes)
				{
					// contain everything within a beat
					int chunkTicks = process(note, NOTE_LENGTH, lineNumber, columnNumber);
					used += chunkTicks;
					m_timePos += chunkTicks;
				}
				//len = used;

				// adjust by advancing to the next discrete value
				// to fix the division imperfections
				if (used % DEFAULT_LENGTH != 0)
				{
					m_timePos += DEFAULT_LENGTH - used;
					//len = 0;
				}
			}
			else
			{
				m_timePos += process(word, DEFAULT_LENGTH, lineNumber, columnNumber);
			}

			//m_timePos += len; // advance
		}
	}
}

int SimpleParser::process(QString note, int NOTE_LENGTH, int lineNumber, int columnNumber)
{
	StringReader s = StringReader(note);
	s.setAt(lineNumber, columnNumber);

	char c = s.advance();

	int totalProcessed = 0;

	switch (c)
	{
	case '|':
	case '/':
	case '\\':
		break;
	case '-': {
		if (m_insideChord)
		{
			if (!m_chord.empty())
			{
				for (auto& note : m_chord)
				{
					note.setLength(note.length() + NOTE_LENGTH);
				}
				// We don't advance m_timePos here;
				// It is handled when the chord ']' closes
			}
		}
		else
		{
			if (!m_notes.empty())
			{
				auto& lastNote = m_notes.back();
				lastNote.setLength(lastNote.length() + NOTE_LENGTH);
			}
			totalProcessed = NOTE_LENGTH;
		}
		break;
	}
	case 'r': // @todo fix match with RE Komal in SARGAM
	case 'x':
	case 'X': {
		// m_timePos += NOTE_LENGTH;
		totalProcessed = NOTE_LENGTH;
		break;
	}
	case '#': {
		// @todo needs testing
		s.consume(UNTIL_END_OF_LINE);
		break;
	}
	case '[': {
		if (m_insideChord) { throw ParserError(s.pos() + "cannot nest chords"); }
		m_insideChord = true;
		break;
	}
	case ']': {
		if (!m_insideChord) { throw ParserError(s.pos() + "unexpected ]"); }
		m_insideChord = false;

		if (!m_chord.empty())
		{
			int chordLength = 0; // NOTE_LENGTH;
			for (const auto& note : m_chord)
			{
				chordLength = qMax(chordLength, (int)note.length());
			}

			// 2. Sync all notes in the chord to this length
			for (auto& note : m_chord)
			{
				note.setLength(chordLength);
			}

			//m_timePos += chordLength;
			std::move(m_chord.begin(), m_chord.end(), std::back_inserter(m_notes));
			m_chord.clear();

			totalProcessed = chordLength;
		}

		break;
	}
	default: {
		int key = pianoKey(c);

		if (key == -1) { throw ParserError(s.pos() + "unexpected character: " + c); }

		auto attribs = s.readString(NOTE_ATTRIBUTES);

		key += attribs.count('#');
		key -= attribs.count('b');

		int octave = DEFAULT_OCTAVE;
		octave += attribs.count(OCTAVE_UP);
		octave -= attribs.count(OCTAVE_DOWN);
		key += octave * 12;

		auto& destination = m_insideChord ? m_chord : m_notes;
		destination.emplace_back(NOTE_LENGTH, m_timePos, key);

		if (!m_insideChord) { totalProcessed = NOTE_LENGTH; }
	}

	} // switch

	return totalProcessed;
}


std::vector<const Model*> SimpleParser::write(MidiClip* clipInPianoRoll)
{
	writeNotesToMidiClip(m_notes, clipInPianoRoll);
	return {clipInPianoRoll};
}

bool SimpleParser::supportsClipImport()
{ return false; }

QString SimpleParser::importFromClip(const MidiClip*)
{ return ""; }

QString SimpleParser::importFromSong() { return ""; }

bool SimpleParser::supportsSongImport() { return false; }




} // namespace lmms::melodyeditor
