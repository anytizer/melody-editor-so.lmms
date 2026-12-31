/**
 * ABCParser.h
 *
 * Copyright (c) 2026 Bimal Poudel <anytizer@users.noreply.github.com>
 * Copyright (c) 2026 Alex <allejok96@users.noreply.github.com>
 */

#ifndef MELODY_EDITOR_ABC_PARSER_H
#define MELODY_EDITOR_ABC_PARSER_H

#include "../includes/Utilities.h"
#include "MidiClip.h"
#include "Note.h"
#include "AbstractParser.h"


namespace lmms::melodyeditor
{


class MELODYEDITOR_EXPORT ABCParser : public AbstractParser
{
public:
	explicit ABCParser() = default;
	~ABCParser() {}

	QString name() const override { return MelodyEditorStrings::abc; } // "ABC Notation (.abc)";
	QString icon() const override { return "ns-abc"; }
	QString help() const override { return "TODO"; }
	QString logMessages() const override { return ""; }

	void parse(const QString& string) override;

	// Since we only write to piano roll,
	// it is safe to write even if piano roll was previously changed
	bool isSafeToWrite(const MidiClip* clipInPianoRoll, const std::vector<const Model*>& previous)
	{
		return std::find(previous.begin(), previous.end(), clipInPianoRoll) != previous.end();
	}


	std::vector<const Model*> write(MidiClip* clipInPianoRoll) override;
	//! Generate a string representation of the given MidiClip
	QString importFromClip(const MidiClip*) override;
	//override;
	bool supportsClipImport() override;
	QString importFromSong() override;
	bool supportsSongImport() override;

private:
	std::vector<Note> m_notes = {};
};


}

#endif // MELODY_EDITOR_ABC_PARSER_H
