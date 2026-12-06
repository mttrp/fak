# FAK 

## DESC

The first version of this piece of software is 0.15 since I was working on it locally for some time.

Original purpose of this thing was to get rid of repetitive code I had to write every time I needed to start some graphical project, so there it is.

## INST

(`cmake . && make`)

CMake options:
- DEBUG(=OFF): Enables the FAK_DBG preprocessor definition which activates the dbg/ functions interfaces.
- SANITIZE(=OFF): Enable the -fsanitize=address option
- MINGW(=OFF): Build with MinGW gcc; outputs PE executable for Windows. Also makes SFML link statically
- OPTIMIZE(=OFF): Enable the -O3 option

## DIRS

FAK is split on multiple directories with their themes and purpose:
- app/: Folder with your application/game/program sources. Main entry point there is app/bios.cpp, which is used by the kernel to initialize states and scenes as the program starts up.
- bios/: Folder with constants and kernel settings/properties. Acts as a runtime interface between the kernel and the application.
- core/: Folder with the kernel/core sources. int main() is located in there, and basically it just does some system stuff and AppScenes that actually do something useful.
- dbg/: Folder with debug calls. Simple inline calls to draw rectangles, text, lines, circles and bind keys for debugging. Also everything there only works if you enable the DEBUG=ON feature in CMake.
- io/: Folder with SFML keyboard, mouse and events input and window output.
- lib/: Folder with external libraries.
- skt/: Folder with standard kernel tools. Optional modules that are embedded into the kernel, can be managed by application.
- utl/: Folder with utilities. Internal libraries?...

