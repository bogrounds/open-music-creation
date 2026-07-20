---
name: new-juce-plugin
description: Scaffold a new JUCE VST3/AU/Standalone plugin in this repo's multi-plugin CMake layout. Use when the user gives a plugin name and asks to create/scaffold/add a new plugin.
---

# New JUCE Plugin

Scaffolds a new plugin under `Plugins/<Name>/` in this repo, following the
`Plugins/GainPlugin` template, and wires it into the root `CMakeLists.txt`.

## Inputs

- Plugin name in PascalCase, e.g. `SimpleGain`. If the user gives a name with
  spaces or lowercase, convert it to PascalCase for the folder/target/class
  names, and use a spaced Title Case version for `PRODUCT_NAME`.

## Steps

1. **Confirm the name isn't taken.** Check `Plugins/<Name>` doesn't already
   exist.

2. **Pick a unique 4-character `PLUGIN_CODE`.** Grep all existing
   `Plugins/*/CMakeLists.txt` for `PLUGIN_CODE` values already in use. Derive
   a new 4-char code from the plugin name (e.g. first 4 letters, capitalized,
   first letter uppercase rest lowercase per Steinberg convention) and adjust
   if it collides. `PLUGIN_MANUFACTURER_CODE` stays `Omcr` (shared company
   code) unless the user says otherwise.

3. **Create `Plugins/<Name>/CMakeLists.txt`**, modeled on
   `Plugins/GainPlugin/CMakeLists.txt`:
   - `juce_add_plugin(<Name> ...)` with `COMPANY_NAME "OpenMusicCreation"`,
     the manufacturer/plugin codes from step 2, `FORMATS VST3 AU Standalone`,
     and `PRODUCT_NAME "<Title Case Name>"`.
   - `target_sources` for `Source/PluginProcessor.cpp` and
     `Source/PluginEditor.cpp`.
   - Same `target_compile_definitions` and `target_link_libraries` blocks as
     GainPlugin (`juce_audio_utils`, `juce_dsp`, recommended flag sets).

4. **Create `Plugins/<Name>/Source/{PluginProcessor,PluginEditor}.{h,cpp}`**,
   copied from GainPlugin's sources with all `GainPlugin` identifiers renamed
   to `<Name>` (class names `<Name>AudioProcessor` /
   `<Name>AudioProcessorEditor`). Keep the DSP as a simple passthrough or gain
   stage by default — the user will ask for real DSP separately. Do not
   invent extra features beyond what GainPlugin has unless asked.

5. **Register the plugin** by adding
   `add_subdirectory(Plugins/<Name>)` to the root `CMakeLists.txt`, right
   after the existing `add_subdirectory` line(s).

6. **Reconfigure and build** to verify it compiles:
   ```
   cmake -B build -S . -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
   cmake --build build --target <Name>_Standalone -j 8
   ```
   Fix any errors before reporting success. Don't run the app unless asked.

7. Report what was created and the exact build/run commands for the new
   plugin, in 2-3 sentences — no need to restate the whole file tree.

## Notes

- JUCE itself is fetched once at the root and shared by all plugins — never
  add another `FetchContent_Declare(JUCE ...)` in a plugin's CMakeLists.
- If the user wants shared DSP/utility code across plugins, that belongs in
  a `Shared/` directory (not yet created) linked as its own CMake target —
  ask before creating it, don't add it speculatively.
