#pragma once
#include "afxdb.h"
class CDBDef :
	public CDatabase
{
public:
	CDBDef(void);
	~CDBDef(void);

	// Die nächsten beiden Funktionen sind Workarounds zu zwei Bugs in CDatabase
	// Ob wir den 2. Workaround überhaupt brauchen weiss ich noch nicht so genau.
	// Aktiv eingebunden habe ich zunächst nur den ersten.
	// Siehe auch:
	// http://mariusbancila.ro/blog/2013/03/06/second-cdatabase-bug-in-mfc-in-visual-studio-2012/
	// und
	// http://mariusbancila.ro/blog/2013/02/15/cdatabase-bug-in-mfc-in-vs2012/
	virtual BOOL OpenEx(LPCTSTR lpszConnectString, DWORD dwOptions = 0);
	CString GetConnectEx();  
};

