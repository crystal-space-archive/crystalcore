# Microsoft Developer Studio Project File - Name="appcrystalcore" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=appcrystalcore - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "appcrystalcore.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "appcrystalcore.mak" CFG="appcrystalcore - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "appcrystalcore - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE "appcrystalcore - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "appcrystalcore - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "release"
# PROP BASE Intermediate_Dir "release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "..\..\out\release\build\appcrystalcore\"
# PROP Intermediate_Dir "..\..\out\release\build\appcrystalcore\"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /vmb /vms /W3 /Gm /G5 /D "WIN32" /FD /c
# ADD CPP /nologo /vmb /vms /W3 /Gm /GX /G5 /FD /c /Gy /GF /MD /Ob2 /Og /Oi /Ot /Oy /D "_MT" /D "_MBCS" /D "NDEBUG" /D "_WINDOWS" /D "USE_CEL" /D "WIN32" /D "CS_WIN32_CSCONFIG" /D "__CRYSTAL_SPACE__"  /I "." /I "..\.." /I "..\..\src" /I "..\..\src\behaviours" /I "..\..\..\CS\include" /I "$(CRYSTAL)\include" /I "$(CRYSTAL)\include\crystalspace" /I "..\..\..\cel\include" /I "$(CEL)\include" /I "$(CEL)\include\cel"
# ADD BASE MTL /nologo /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /mktyplib203 /o "NUL" /win32 /D "NDEBUG" /D "_WINDOWS" /D "USE_CEL"
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409 /fo".\..\..\out\release\build\appcrystalcore\appcrystalcore.res" /D "NDEBUG" /D "_WINDOWS" /D "USE_CEL" /D "CS_WIN32_CSCONFIG" /D "__CRYSTAL_SPACE__" /i "." /i "..\.." /i "..\..\src" /i "..\..\src\behaviours" /i "..\..\..\CS\include" /i "$(CRYSTAL)\include" /i "$(CRYSTAL)\include\crystalspace" /i "..\..\..\cel\include" /i "$(CEL)\include" /i "$(CEL)\include\cel"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo 
LINK32=link.exe
# ADD BASE LINK32 user32.lib gdi32.lib advapi32.lib /nologo /machine:I386
# ADD LINK32 shell32.lib user32.lib gdi32.lib advapi32.lib libcstool.lib libcsgfx.lib libcsgeom.lib libcsutil.lib libceltool.lib  /nologo /version:4.0 /machine:I386 /OPT:NOREF /out:"..\..\crystalcore.exe" /subsystem:windows /libpath:"..\..\..\CS\out\release\libs" /libpath:"..\..\..\CS\libs\csutil\win32" /libpath:"$(CRYSTAL)\out\release\libs" /libpath:"$(CRYSTAL)\libs" /libpath:"$(CRYSTAL)\libs\csutil\win32" /libpath:"..\..\..\CS\out\debug\libs" /libpath:"$(CRYSTAL)\out\debug\libs" /libpath:"..\..\..\cel\out\release\libs" /libpath:"$(CEL)\out\release\libs" /libpath:"$(CEL)\libs" /libpath:"..\..\..\cel\out\debug\libs" /libpath:"$(CEL)\out\debug\libs" 
# Begin Special Build Tool
SOURCE="$(InputPath)"
# End Special Build Tool

!ELSEIF  "$(CFG)" == "appcrystalcore - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "debug"
# PROP BASE Intermediate_Dir "debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "..\..\out\debug\build\appcrystalcore\"
# PROP Intermediate_Dir "..\..\out\debug\build\appcrystalcore\"
# PROP Ignore_Export_Lib 1
# PROP Target_Dir ""
# ADD BASE CPP /nologo /vmb /vms /W3 /Gm /G5 /D "WIN32" /FD /c
# ADD CPP /nologo /vmb /vms /W3 /Gm /GX /G5 /FD /c /GR /MDd /ZI /Od /D "_MT" /D "_MBCS" /D "_DEBUG" /D "CS_DEBUG" /D "_WINDOWS" /D "USE_CEL" /D "WIN32" /D "CS_WIN32_CSCONFIG" /D "__CRYSTAL_SPACE__"  /I "." /I "..\.." /I "..\..\src" /I "..\..\src\behaviours" /I "..\..\..\CS\include" /I "$(CRYSTAL)\include" /I "$(CRYSTAL)\include\crystalspace" /I "..\..\..\cel\include" /I "$(CEL)\include" /I "$(CEL)\include\cel"
# ADD BASE MTL /nologo /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /mktyplib203 /o "NUL" /win32 /D "_DEBUG" /D "CS_DEBUG" /D "_WINDOWS" /D "USE_CEL"
# ADD BASE RSC /l 0x409
# ADD RSC /l 0x409 /fo".\..\..\out\debug\build\appcrystalcore\appcrystalcore.res" /D "_DEBUG" /D "CS_DEBUG" /D "_WINDOWS" /D "USE_CEL" /D "CS_WIN32_CSCONFIG" /D "__CRYSTAL_SPACE__" /i "." /i "..\.." /i "..\..\src" /i "..\..\src\behaviours" /i "..\..\..\CS\include" /i "$(CRYSTAL)\include" /i "$(CRYSTAL)\include\crystalspace" /i "..\..\..\cel\include" /i "$(CEL)\include" /i "$(CEL)\include\cel"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo 
LINK32=link.exe
# ADD BASE LINK32 user32.lib gdi32.lib advapi32.lib /nologo /machine:I386
# ADD LINK32 shell32.lib user32.lib gdi32.lib advapi32.lib libcstool_d.lib libcsgfx_d.lib libcsgeom_d.lib libcsutil_d.lib libceltool_d.lib  /nologo /version:4.0 /machine:I386 /debug /pdbtype:sept /out:"..\..\crystalcore.exe" /subsystem:console /libpath:"..\..\..\CS\out\release\libs" /libpath:"..\..\..\CS\libs\csutil\win32" /libpath:"$(CRYSTAL)\out\release\libs" /libpath:"$(CRYSTAL)\libs" /libpath:"$(CRYSTAL)\libs\csutil\win32" /libpath:"..\..\..\CS\out\debug\libs" /libpath:"$(CRYSTAL)\out\debug\libs" /libpath:"..\..\..\cel\out\release\libs" /libpath:"$(CEL)\out\release\libs" /libpath:"$(CEL)\libs" /libpath:"..\..\..\cel\out\debug\libs" /libpath:"$(CEL)\out\debug\libs" 
# Begin Special Build Tool
SOURCE="$(InputPath)"
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "appcrystalcore - Win32 Release"
# Name "appcrystalcore - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\src\application.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviourlayer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_base.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_comscreenctrl.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_creature.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_laserbeam.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_level.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_player.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_teleport.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_weaponeffect.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\levelloader.cpp
# End Source File
# Begin Source File

SOURCE=..\..\src\main.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\src\application.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviourlayer.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_base.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_comscreenctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_creature.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_laserbeam.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_level.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_player.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_teleport.h
# End Source File
# Begin Source File

SOURCE=..\..\src\behaviours\be_weaponeffect.h
# End Source File
# Begin Source File

SOURCE=..\..\src\crystalcore.h
# End Source File
# Begin Source File

SOURCE=..\..\src\levelloader.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\mk\msvc\appcrystalcore.rc
# End Source File
# End Group
# End Target
# End Project
