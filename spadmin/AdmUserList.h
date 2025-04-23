// AdmUserList.h: Schnittstelle für die Klasse CAdmUserList.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ADMUSERLIST_H__4EC23162_7CF2_4A87_9E6C_4FFD3C8262A3__INCLUDED_)
#define AFX_ADMUSERLIST_H__4EC23162_7CF2_4A87_9E6C_4FFD3C8262A3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "AdmUser.h"
#include <afxtempl.h>

class CAdmUserList: public CTypedPtrList < CObList, CAdmUser*>  
{
public:
	bool AddUser(CAdmUser* pUser);
	CAdmUser* FindUserByName(CString name);
	bool RemoveUser(CString name);
	bool AddUser(CString name, CString pass, int rights, CString email);
	CAdmUserList();
	virtual ~CAdmUserList();

};

#endif // !defined(AFX_ADMUSERLIST_H__4EC23162_7CF2_4A87_9E6C_4FFD3C8262A3__INCLUDED_)
