# Faking todo

- make MINGW option of CMakeLists not dependent on hardcoded paths to local binaries
- fix the strange camera movement bug (sometimes it behaves strangely)
- refactor application exit into core::kernel::shutdown
- add system cursor interface to io::window
- io::evproc should handle io::ms::frameMovement properly in the default mode