#include "stdafx.h"
#include ".\regex.h"

#pragma warning(disable: 4018)  // Signed/unsigned mismatch
#include "atlrx.h"
#pragma warning(default: 4018)  // Signed/unsigned mismatch

CRegex::CRegex(void)
{
}

CRegex::~CRegex(void)
{
}

/*
	ACHTUNG!!!
	Für Whitespaces gibt es KEIN \s!!!
	Hierfür muss \b (+\n) benutzt werden!

	Siehe https://msdn.microsoft.com/de-de/library/k3zs4axe%28v=vs.80%29.aspx

	Abbreviation 	Matches
	\a				Any alphanumeric character: ([a-zA-Z0-9])
	\b				White space (blank): ([ \\t])
	\c				Any alphabetic character: ([a-zA-Z])
	\d				Any decimal digit: ([0-9])
	\h				Any hexadecimal digit: ([0-9a-fA-F])
	\n				Newline: (\r|(\r?\n))
	\q				A quoted string: (\"[^\"]*\")|(\'[^\']*\')
	\w				A simple word: ([a-zA-Z]+)
	\z				An integer: ([0-9]+)

	Gruppierungen in Perl (...) müssen hier so geschrieben werden: {...}

	Beispiel: "^\\b*{a-z0-9}={a-z0-9}\\b*\\n*"
	Liefert pMatchesOut mit 2 Elementen


*/
BOOL CRegex::Match(CString strToTest, CString strRegex, BOOL bCaseSensitive, CStringArray* pMatchesOut) {
	CAtlRegExp <> regex;
	
	if (!strToTest.GetLength()) { return FALSE; }
	if (!strRegex.GetLength()) { return FALSE; }
	
	REParseError status = regex.Parse(strRegex, bCaseSensitive);

	if (REPARSE_ERROR_OK == status) {
		// valid regex pattern, now try to match the content

		CAtlREMatchContext<> mc;
		if (regex.Match(strToTest, &mc)) {
			// Sollen die Matches zurückgegeben werden?
			if (pMatchesOut) {
				// content match, show match-group
				for (UINT nGroupIndex = 0; nGroupIndex < mc.m_uNumGroups; ++nGroupIndex) {
					const CAtlREMatchContext<>::RECHAR* szStart = 0;
					const CAtlREMatchContext<>::RECHAR* szEnd = 0;
					mc.GetMatch(nGroupIndex, &szStart, &szEnd);
					ptrdiff_t nLength = szEnd - szStart;
					CString text(szStart, nLength);
					pMatchesOut->Add(text);
				}
			}
			return TRUE;
		}
	}

	return FALSE;
}

void CRegex::FindFiles(CString strDir, CString strRegex, BOOL bRecursive, CStringArray* pFilesOut) {
	CFileFind finder;

	if (!strDir.GetLength()) { return; }

	if (strDir.ReverseFind('\\') != (strDir.GetLength()-1)) {
		strDir += "\\";
	}
	
	BOOL bWorking = finder.FindFile(strDir + "*.*");
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		CString path = finder.GetFilePath();
		if (!finder.IsDots()) {
			if (finder.IsDirectory()) {
				//TRACE("found directory " + finder.GetFilePath() + "\n");
				if (bRecursive) {
					FindFiles(finder.GetFilePath(), strRegex, bRecursive, pFilesOut);
				}
			} else {
				//TRACE("found file      " + finder.GetFilePath() + "\n");
				if (CRegex::Match(finder.GetFileName(), strRegex)) {
					pFilesOut->Add(finder.GetFilePath());
				}
			}
		}
	}
}