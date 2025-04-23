// pilotini.h: Schnittstelle für die Klasse Cpilotini.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PILOTINI_H__264EB533_74D1_4C5C_BE59_6BDF6EE4C341__INCLUDED_)
#define AFX_PILOTINI_H__264EB533_74D1_4C5C_BE59_6BDF6EE4C341__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CIstoolDoc;

class Cpilotini  
{
public:
	Cpilotini();
	virtual ~Cpilotini();

	static BOOL WriteProjectProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue );
	static CString GetProjectProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault = NULL );
	static BOOL WriteSPilotProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue );
	static BOOL WriteSPilotProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, int iValue );
	static BOOL WriteSPilotProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, UINT uValue );
	static CString GetSPilotProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault = NULL );
	static void InitProfile(CString group,CString name, CString value);
	static void InitializeINIFile(CIstoolDoc * pdoc);
	static void read_project_inivalues();


private:
	static void CheckProfiles();
	static void SetProjectINI();
	static void SetSPilotINI();

	static BOOL projectIsOpen;
	static CString spilot_inifile;
	static CString project_inifile;
	static CString progdir;

// caching
	static CString aliases_DN_BESCHR;
	static CString aliases_DN_ERGAENZ1;
	static CString aliases_DN_ERGAENZ2;
	static CString aliases_DN_LISTE1;
	static CString aliases_DN_LISTE2;
	static CString aliases_DN_ZUSATZT;
	static CString aliases_DN_ERGAENZ3;
	static CString aliases_DN_ERGAENZ4;

	static CString multiuser_share;

};

#endif // !defined(AFX_PILOTINI_H__264EB533_74D1_4C5C_BE59_6BDF6EE4C341__INCLUDED_)
