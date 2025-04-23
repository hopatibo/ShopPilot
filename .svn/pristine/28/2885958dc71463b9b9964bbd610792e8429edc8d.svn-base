// AdmUser.cpp: Implementierung der Klasse CAdmUser.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "AdmUser.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CAdmUser, CObject, VERSIONABLE_SCHEMA | ADMSCHEMA)

CAdmUser::CAdmUser()
{
	groups = 0;
}

CAdmUser::CAdmUser(CAdmUser* pUser)
{
	user		= pUser->user;
	password	= pUser->password;
	email		= pUser->email;
	groups		= pUser->groups;
}

CAdmUser::~CAdmUser()
{

}


void CAdmUser::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ){

		ar << groups;
	    ar << user;
		CString p = Encrypt(password);
		ar << p;
		ar << email;

		// reserved for future use
		ar <<	dummy1;
		ar <<	dummy2;
		ar <<	dummy3;
		ar <<	dummy4;
		ar <<	dummy5;
		ar <<	dummy6;
	}
	else {
		ar >> groups;
	    ar >> user;
		CString p;
		ar >> p;
		password = Decrypt(p);
		ar >> email;

		// reserved for future use
		ar >>	dummy1;
		ar >>	dummy2;
		ar >>	dummy3;
		ar >>	dummy4;
		ar >>	dummy5;
		ar >>	dummy6;
	}
}

CString CAdmUser::Encrypt(CString p)
{
	int xorop = 13;
	int length = p.GetLength();

	char* str = (char*) malloc (length * sizeof(char));
	for (int i = 0; i < length; i++) {
		str[i] = p.GetAt(i);
		str[i] ^= xorop;
	}
	
	CString r;

	for (int i = 0; i < length; i++) {
		r.Insert(i, str[i]);
	}

	return r;
}

CString CAdmUser::Decrypt(CString p)
{
	return Encrypt(p);
}

bool CAdmUser::HasGroup(unsigned int r)
{
	if ((groups & r) > 0)
		return true;
	else 
		return false;
}
