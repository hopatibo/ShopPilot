#pragma once
#include "afx.h"

class CRegex :
	public CObject
{
public:
	CRegex(void);
	~CRegex(void);

	// Regex auf String anwenden, mit Rückgabe der Matches per optionalem Parameter
	static BOOL Match(	CString strToTest, 
						CString strRegex, 
						BOOL bCaseSensitive = FALSE, 
						CStringArray* pMatchesOut = NULL
	); 

	/*
		Beispiel: _T("\\.{jpe?g}|{gif}|{png}$")
		Findet Dateien mit:
			- *.jpg
			- *.jpeg
			- *.gif
			- *.png
		am String-Ende
	*/

	// Dateien in Verzeichnis per Regex suchen (optional auch rekursiv)
	static void FindFiles(CString strDir, CString strRegex, BOOL bRecursive, CStringArray* pFilesOut);
};
