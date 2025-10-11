This repo contains the FW for the various Mikrolysreklamen

| Define | What does it do? |
|--------|------------------|
| TEST   | Run some file system tests, also set green or red color after every file system operation to indicate success or failure (not compatible with actually running pgmplayer and looking at nice sequences) |
| RGBTEST | Run RGBtest at startup (can be enabled for normal use) |

\<Major.Minor.Patch\>

## v0.2.0
- Fixed bug where pgmplayer crashes if the playlist.txt has both cr and lf as newline characters (it only looked for lf)
- Added more ifdefs for testing
- Fixed bulb mapping for last character in UKA21
- Fixed conversion from ascii to byte (off by one (to the power of 10))
- Fixed the case where the bulbs are not in order (special case for UKA21), by buffering one whole pgm frame (line), then translating to frameBuffer
- Built release hex

## v0.1.0
- Semi working pgmplayer

## v0.0.1
- Initial FW, runs from local memory. Limited implemented effects.


The SD-card must be formatted in FATFS, when formatting from windows choose "FAT32"

The SDcard must contain a file named playlist.txt (Case sensitive?), this file must contain the name of a .pgm file on each line, without the file ending, the file must be terminated by a newline '\n'

File names is only supported in the 8.3 format. 1-8 character file name file name must not contain '.' and 3 character file ending (pgm)

Using FATFS: http://elm-chan.org/fsw/ff/00index_e.html