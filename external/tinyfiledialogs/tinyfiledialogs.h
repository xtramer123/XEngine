/* If you are using a C++ compiler to compile tinyfiledialogs.c (maybe renamed with an extension ".cpp")
then comment out << extern "C" >> bellow in this header file) */

/*_________
 /         \ tinyfiledialogs.h v3.8.8 [Apr 22, 2021] zlib licence
 |tiny file| Unique header file created [November 9, 2014]
 | dialogs | Copyright (c) 2014 - 2021 Guillaume Vareille http://ysengrin.com
 \____  ___/ http://tinyfiledialogs.sourceforge.net
      \|     git clone http://git.code.sf.net/p/tinyfiledialogs/code tinyfd
 ____________________________________________
|                                            |
|   email: tinyfiledialogs at ysengrin.com   |
|____________________________________________|
 ________________________________________________________________________________
|  ____________________________________________________________________________  |
| |                                                                            | |
| | on windows:                                                                | |
| |  - for UTF-16, use the wchar_t functions at the bottom of the header file  | |
| |  - _wfopen() requires wchar_t                                              | |
| |                                                                            | |
| |  - in tinyfiledialogs, char is UTF-8 by default (since v3.6)               | |
| |  - but fopen() expects MBCS (not UTF-8)                                    | |
| |  - if you want char to be MBCS: set tinyfd_winUtf8 to 0                    | |
| |                                                                            | |
| |  - alternatively, tinyfiledialogs provides                                 | |
| |                        functions to convert between UTF-8, UTF-16 and MBCS | |
| |____________________________________________________________________________| |
|________________________________________________________________________________|

If you like tinyfiledialogs, please upvote my stackoverflow answer
https://stackoverflow.com/a/47651444

- License -
This software is provided 'as-is', without any express or implied
warranty.  In no event will the authors be held liable for any damages
arising from the use of this software.
Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:
1. The origin of this software must not be misrepresented; you must not
claim that you wrote the original software.  If you use this software
in a product, an acknowledgment in the product documentation would be
appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be
misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
*/

#ifndef TINYFILEDIALOGS_H
#define TINYFILEDIALOGS_H

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************************************/
/**************************************** UTF-8 on Windows ********************************************/
/******************************************************************************************************/
#ifdef _WIN32
extern int tinyfd_winUtf8;
char * tinyfd_utf8toMbcs(char const * aUtf8string);
char * tinyfd_utf16toMbcs(wchar_t const * aUtf16string);
wchar_t * tinyfd_mbcsTo16(char const * aMbcsString);
char * tinyfd_mbcsTo8(char const * aMbcsString);
wchar_t * tinyfd_utf8to16(char const * aUtf8string);
char * tinyfd_utf16to8(wchar_t const * aUtf16string);
#endif

char const * tinyfd_getGlobalChar(char const * aCharVariableName);
int tinyfd_getGlobalInt(char const * aIntVariableName);
int tinyfd_setGlobalInt(char const * aIntVariableName, int aValue);

extern char tinyfd_version[8];
extern char tinyfd_needs[];
extern int tinyfd_verbose;
extern int tinyfd_silent;
extern int tinyfd_allowCursesDialogs;
extern int tinyfd_forceConsole;
extern int tinyfd_assumeGraphicDisplay;
extern char tinyfd_response[1024];

void tinyfd_beep(void);

int tinyfd_notifyPopup(
	char const * aTitle,
	char const * aMessage,
	char const * aIconType);

int tinyfd_messageBox(
	char const * aTitle,
	char const * aMessage,
	char const * aDialogType,
	char const * aIconType,
	int aDefaultButton);

char * tinyfd_inputBox(
	char const * aTitle,
	char const * aMessage,
	char const * aDefaultInput);

char * tinyfd_saveFileDialog(
	char const * aTitle,
	char const * aDefaultPathAndFile,
	int aNumOfFilterPatterns,
	char const * const * aFilterPatterns,
	char const * aSingleFilterDescription);

char * tinyfd_openFileDialog(
	char const * aTitle,
	char const * aDefaultPathAndFile,
	int aNumOfFilterPatterns,
	char const * const * aFilterPatterns,
	char const * aSingleFilterDescription,
	int aAllowMultipleSelects);

char * tinyfd_selectFolderDialog(
	char const * aTitle,
	char const * aDefaultPath);

char * tinyfd_colorChooser(
	char const * aTitle,
	char const * aDefaultHexRGB,
	unsigned char const aDefaultRGB[3],
	unsigned char aoResultRGB[3]);

#ifdef _WIN32
int tinyfd_notifyPopupW(
	wchar_t const * aTitle,
	wchar_t const * aMessage,
	wchar_t const * aIconType);

int tinyfd_messageBoxW(
	wchar_t const * aTitle,
	wchar_t const * aMessage,
	wchar_t const * aDialogType,
	wchar_t const * aIconType,
	int aDefaultButton);

wchar_t * tinyfd_inputBoxW(
	wchar_t const * aTitle,
	wchar_t const * aMessage,
	wchar_t const * aDefaultInput);

wchar_t * tinyfd_saveFileDialogW(
	wchar_t const * aTitle,
	wchar_t const * aDefaultPathAndFile,
	int aNumOfFilterPatterns,
	wchar_t const * const * aFilterPatterns,
	wchar_t const * aSingleFilterDescription);

wchar_t * tinyfd_openFileDialogW(
	wchar_t const * aTitle,
	wchar_t const * aDefaultPathAndFile,
	int aNumOfFilterPatterns,
	wchar_t const * const * aFilterPatterns,
	wchar_t const * aSingleFilterDescription,
	int aAllowMultipleSelects);

wchar_t * tinyfd_selectFolderDialogW(
	wchar_t const * aTitle,
	wchar_t const * aDefaultPath);

wchar_t * tinyfd_colorChooserW(
	wchar_t const * aTitle,
	wchar_t const * aDefaultHexRGB,
	unsigned char const aDefaultRGB[3],
	unsigned char aoResultRGB[3]);
#endif

#ifdef	__cplusplus
}
#endif

#endif
