Crystal Core: FPS Demo Game for Crystal Space
http://www.crystalspace3d.org/

By Jorrit Tyberghein <jorrit.tyberghein@gmail.com>
(C)2004 Jorrit Tyberghein

Contents
1. Introduction
2. Building and Installing
3. Usage
4. Contact


~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

1. Introduction

Crystal Core is a simple FPS demo game to show what Crystal Space and
CEL can do. It is also documented very well so that this game can be used
as a tutorial on how to use Crystal Space and CEL.

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

2. Building and installing

You can build the project on Unix, Msys/Mingw, and Cygwin using the Jam build
tool. Microsoft Visual-C++ users can build the project using the project files
in the crystalcore/mk/msvc directory.

2.1 Jam

 The build system is based upon Jam rather than 'make'.  If you do not yet have
 jam installed, then check your distribution for a Jam package or download the
 source and compile/install Jam yourself.  You can find the source here:

    ftp://ftp.perforce.com/pub/jam/

 You will need at least version 2.4.

2.1.1 Environment Variables

 Make sure that CRYSTAL points to wherever you put Crystal Space. This
 project requires the latest version of Crystal Space (from CVS).

 Make sure that CEL points to wherever you put CEL. This project requires
 the latest version of CEL (from CVS).

2.1.2 Building

 1. Go to the top-level directory in the project tree.
 2. Run "./configure", possibly with some options, if you wish.  You can see a
    list of possible options by invoking configure with the "--help".
 3. Run "jam".

2.1.3 Installing

 1. Build the project.
 2. Ensure that you have write permissions to the install directories. On
    Unix/Linux this usually means that you need to be the 'root' user.
 3. Run "jam install".

2.2 Microsoft Visual-C++

 1. Open the workspace file crystalcore/mk/msvc/wkscrystalcore.
 2. Set "grpall_crystalcore" as the active project.
 3. Choose "Release" or "Debug" build mode.
 4. Build the project.

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

3. Usage

Before running Crystal Core you need to get the data files from:

  http://www.crystalspace3d.org/support/crystalcore/

The following files must be downloaded and placed in the appropriate folder:

         textures.zip -> crystalcore/data/levels
  cc_comcenter_in.zip -> crystalcore/data/levels
        cc_ground.zip -> crystalcore/data/levels
   cc_ground_terr.zip -> crystalcore/data/levels
           cc_lab.zip -> crystalcore/data/levels
         entities.zip -> crystalcore/data
           models.zip -> crystalcore/data
    game_textures.zip -> crystalcore/data

In addition to that you must also check out the SVN repository from
https://www.crystalspace3d.org/svn/cc and then point the environment
variable CCDATA to the cc/trunk/art directory. Use this command
to check out the SVN repository:

    svn co https://www.crystalspace3d.org/svn/cc

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

4. Contact

Bug-Reports, suggestions, requests, and greeting cards should be send to
jorrit.tyberghein@gmail.com
