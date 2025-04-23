// FilterObj.cpp: Implementierung der Klasse CKundenFilter.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "FilterObj.h"
#include "Shop.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL( CKundenFilter, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CKundenFilter::CKundenFilter()
{
	mode1 = inactive;
	mode2 = inactive;
	mode3 = inactive;
	operation = opmode::and;
}

CKundenFilter::~CKundenFilter()
{

}


void CKundenFilter::Serialize( CArchive& ar )
{
	if( ar.IsStoring( ) )
	{
		ar << Field1;
		ar << Field2;
		ar << Field3;
		ar << mode1;
		ar << mode2;
		ar << mode3;
		ar << name;
		ar << operation;
		ar << Wort1;
		ar << Wort2;
		ar << Wort3;
	} else {
		int k;
		ar >> Field1;
		ar >> Field2;
		ar >> Field3;
		ar >> k; mode1 =(comparemode) k;
		ar >> k; mode2 =(comparemode) k;
		ar >> k; mode3 =(comparemode) k;
		ar >> name;
		ar >> k; operation =(opmode) k;
		ar >> Wort1;
		ar >> Wort2;
		ar >> Wort3;
	}
}

BOOL CKundenFilter::dofilter(CUserData *u) {
	BOOL res1,res2,res3;
	CString val = u->GetDatabyName(Field1);
	val.MakeLower();
	if (mode1 != inactive ) {
		CString pat = Wort1;
		pat.MakeLower();
		res1 = FilterExe(val,pat,mode1);
	} else 
		res1 = (operation == and);

	val = u->GetDatabyName(Field2);
	val.MakeLower();
	if (mode2 != inactive ) {
		CString pat = Wort2;
		pat.MakeLower();
		res2 = FilterExe(val,pat,mode2);
	} else 
		res2 = (operation == and);

	val = u->GetDatabyName(Field3);
	val.MakeLower();
	if (mode3 != inactive ) {
		CString pat = Wort3;
		pat.MakeLower();
		res3 = FilterExe(val,pat,mode3);
	} else 
		res3 = (operation == and);

	if (operation == and)
		return res1 && res2 && res3;
	else 
		return res1 || res2 || res3;
}


BOOL CKundenFilter::FilterExe(CString val, CString pattern, comparemode mode) {
		if (mode == isequal) {
			if (pattern == val) return TRUE;
			else return FALSE;
		}
		if (mode == isnotequal) {
			if (pattern != val) return TRUE;
			else return FALSE;
		}
		if (mode == ispartof) {
			if (val.Find(pattern) >= 0) return TRUE;
			else return FALSE;
		}
		if (mode == isnotpartof) {
			if (val.Find(pattern) < 0) return TRUE;
			else return FALSE;
		}
		if (mode == begins) {
			if (val.Find(pattern) == 0) return TRUE;
			else return FALSE;
		}
		if (mode == empty) {
			if (val.IsEmpty()) return TRUE;
			else return FALSE;
		}
		if (mode == notempty) {
			if (!val.IsEmpty()) return TRUE;
			else return FALSE;
		}

		return FALSE;
}