# Compiling MelodyEditor as a native plugin for LMMS:

- Clone the source code somewhere.
- Download ABC-Parser as dependency.
- Import this plugin into LMMS's plugin repository.
- Notify your cmake.


## Step 0: Preparation

- Patch LMMS code: `class PianoRollWindow : public Editor, SerializingObject` in __PianoRoll.h__:
- Appending __LMMS_EXPORT__: `class LMMS_EXPORT PianoRollWindow : public Editor, SerializingObject`


## Step 1: Obtain the source code

```
# Some disk location
cd /run/media/USER/DISK/path/to/


# Obtain the sources
git clone https://github.com/anytizer/melody-editor-so.lmms.git


# Pull ABC-Parser
cd melody-editor-so.lmms
git submodule update --init --recursive --remote


# Setup
cd [LMMS]/plugins
ln -s /run/media/USER/DISK/path/to/[melody-editor-so.lmms] MelodyEditor
```

Remember, the name "MelodyEditor" is case-sensitive.


## Step 2

- Enable or Add `MelodyEditor` in [cmake/modules/PluginList.cmake](https://github.com/LMMS/lmms/blob/master/cmake/modules/PluginList.cmake) file.
- Then `make -j$(nproc)` or compile the copy of your LMMS normally.

It will create a new shared object: `libmelodyeditor.so` file into the plugin repository.
**There will be a corresponding .dll file in case of Windows.**


## Step 3

This plugin is now accessible from the LMMS's "Tools" Menu.
