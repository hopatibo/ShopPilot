// AdmUser.h: Schnittstelle für die Klasse CAdmUser.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ADMUSER_H__706545C4_92BC_47C3_A84E_3A511F280502__INCLUDED_)
#define AFX_ADMUSER_H__706545C4_92BC_47C3_A84E_3A511F280502__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define ADMSCHEMA 1

class CAdmUser : public CObject  
{
public:
	CAdmUser();
	virtual ~CAdmUser();
protected:
	DECLARE_SERIAL(CAdmUser)

public:
	virtual void Serialize( CArchive& ar );
	
	int rights;
	CString user;
	CString password;

// reserved for future use
	int	dummy1;
	int	dummy2;
	BOOL dummy3;
	BOOL dummy4;

	CString dummy5;
	CString dummy6;
};

#endif // !defined(AFX_ADMUSER_H__706545C4_92BC_47C3_A84E_3A511F280502__INCLUDED_)
