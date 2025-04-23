// AdmUserList.cpp: Implementierung der Klasse CAdmUserList.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdafx.h"
#include "AdmUserList.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CAdmUserList::CAdmUserList()
{

}

CAdmUserList::~CAdmUserList()
{
	CAdmUser* pu;
	while (GetCount() > 0) {
		pu = RemoveTail();
		delete pu;
	}
}

bool CAdmUserList::AddUser(CString name, CString pass, int rights, CString email)
{
	if (FindUserByName(name)) return false;
	CAdmUser* pUser = new CAdmUser;

	pUser->user = name;
	pUser->password = pass;
	pUser->groups = rights;
	pUser->email = email;

	AddTail(pUser);
	return true;
}

bool CAdmUserList::RemoveUser(CString name)
{
	POSITION pos = GetHeadPosition();
	CAdmUser* pu;
	while (pos) {
		pu = GetAt(pos);
		if (name.CompareNoCase(pu->user) == 0) {
			RemoveAt(pos);
			delete pu;
			return true;
		}
		GetNext(pos);
	}
	return false;
}

CAdmUser* CAdmUserList::FindUserByName(CString name)
{
	POSITION pos = GetHeadPosition();
	CAdmUser* pu;
	while (pos) {
		pu = GetAt(pos);
		if (name.CompareNoCase(pu->user) == 0) {
			return pu;
		}
		GetNext(pos);
	}
	return NULL;
}

bool CAdmUserList::AddUser(CAdmUser* pUser) {
	if (FindUserByName(pUser->user)) return false;
	AddTail(pUser);
	return true;
}