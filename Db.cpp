// Db.cpp: Implementierung der Klasse CDb.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Istooldoc.h"
#include "istool.h"
#include "Shop.h"
#include "Db.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CDb::CDb()
{

}

CDb::~CDb()
{

}


BOOL CDb::ExecuteSQL(CString stmt, BOOL HandleNoException) {
	if (HandleNoException) {
		CDBDef::ExecuteSQL(stmt);
	} else {
		try
		{
			CDBDef::ExecuteSQL(stmt);
		}
		catch(CDBException *e)
		{
			CString result;

			result = e->m_strError + "\r\n" + e->m_strStateNativeOrigin + "\r\n";
			int err = e->m_nRetCode;
			CString errstr; errstr.Format("%d",err);
			result += errstr + "\r\n";
			result += stmt;
			CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
			pdoc->m_shop.myMsgBox(result);
		}
	}
	return true;
}

