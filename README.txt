Crystal Core: FPS Demo Game for Crystal Space
http://crystal.sf.net

By Jorrit Tyberghein <Jorrit.Tyberghein@uz.kuleuven.ac.be>
(C) Jorrit Tyberghein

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

2.1 Jam

 The build system is based upon Jam rather than 'make'.  If you do not yet have
 jam installed, then check your distribution for a Jam package or download the
 source and compile/install Jam yourself.  You can find the source here:

    ftp://ftp.perforce.com/pub/jam/

 You will need at least version 2.4.

2.2 Environment variables

 Make sure that CRYSTAL points to wherever you put Crystal Space. This
 project requires the latest version of Crystal Space (from CVS) and also
 requires that Crystal Space is compiled with the new renderer enabled
 (--enable-new-renderer configure option).

 Make sure that CEL points to wherever you put CEL. This project requires
 the latest version of CEL (from CVS) and also requires that CEL is
 compiled with the new renderer enabled.

2.3 Building

 1. Go to the top-level directory in the project tree.
 2. Run "./configure", possibly with some options, if you wish.  You can see a
    list of possible options by invoking configure with the "--help".
 3. Run "jam".

2.4 Installing

 1. Build the project.
 2. Ensure that you have write permissions to the install directories. On
    Unix/Linux this usually means that you need to be the 'root' user.
 3. Run "jam install".

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

3. Usage

Before running Crystal Core you need to get the data files from
ftp://sunsite.dk/pub/projects/crystal/crystalcore.

The following files must be downloaded from there and placed in
the appropriate folder:
  - textures.zip -> data/levels
  - cc_comcenter_in.zip -> data/levels
  - cc_ground.zip -> data/levels
  - cc_ground_terr.zip -> data/levels
  - cc_lab.zip -> data/levels
  - entities.zip -> data
  - models.zip -> data
  - game_textures.zip -> data

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

4. Contact

Bug-Reports, suggestions, requests, and greeting cards should be send to
Jorrit.Tyberghein@uz.kuleuven.ac.be
