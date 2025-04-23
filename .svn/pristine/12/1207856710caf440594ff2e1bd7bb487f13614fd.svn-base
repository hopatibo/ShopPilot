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

}

CAdmUser::~CAdmUser()
{

}


void CAdmUser::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) ){

		ar << rights;
	    ar << user;
		ar << password;

		// reserved for future use
		ar <<	dummy1;
		ar <<	dummy2;
		ar <<	dummy3;
		ar <<	dummy4;
		ar <<	dummy5;
		ar <<	dummy6;
	}
	else {
		ar >> rights;
	    ar >> user;
		ar >> password;

		// reserved for future use
		ar >>	dummy1;
		ar >>	dummy2;
		ar >>	dummy3;
		ar >>	dummy4;
		ar >>	dummy5;
		ar >>	dummy6;
	}
}