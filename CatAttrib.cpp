// CatAttrib.cpp: Implementierung der Klasse CCatAttrib.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "shop.h"
#include "istool.h"
#include "CatObj.h"
#include "StatObj.h"
#include "Util.h"
#include "CatAttrib.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////


IMPLEMENT_SERIAL( CCatAttribData, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CCatAttribData::CCatAttribData()
{ 
	fp = NULL;
}

CCatAttribData::CCatAttribData(CCatAttribName *an)
{ 
	np = an;
	if ( //FileObj anlegen 
		(np->datatype  == CCatAttribName::BDD_FILEIMG) ||
		(np->datatype  == CCatAttribName::BDD_FILEHTML) ||
		(np->datatype  == CCatAttribName::BDD_FILEMEDIA))
			fp = new CFileObj();
		else 
			fp = NULL;
}

void CCatAttribData::Setup(CCatAttribName *an) {
	np = an;
	if ( //FileObj anlegen 
		(np->datatype  == CCatAttribName::BDD_FILEIMG) ||
		(np->datatype  == CCatAttribName::BDD_FILEHTML) ||
		(np->datatype  == CCatAttribName::BDD_FILEMEDIA)) {
			if (!fp) fp = new CFileObj();
			fp->SetFilename(value);
			fp->Modified = Modified;
			fp->setAutoGenImg(autogenimg);
			fp->setAutoGenImgSrcFile(autogenimg_srcfile);
			fp->setAutoGenImgSrcMD5(autogenimg_srcmd5);
		} else 
			fp = NULL;
}


CCatAttribData::~CCatAttribData()
{
	if (fp) delete fp;
}

void CCatAttribData::SetValue(CString v, CItem *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}

void CCatAttribData::SetValue(CString v, CSubItem *si)
{
	if (value != v) {
		si->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
				
	}
}

void CCatAttribData::SetValue(CString v, CItemEx *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}

void CCatAttribData::SetValue(CString v, CUserData *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}

void CCatAttribData::SetValue(CString v, CAddressData *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}


void CCatAttribData::SetValue(CString v, COrderItem *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}

void CCatAttribData::SetValue(CString v, COrderList *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}

void CCatAttribData::SetValue(CString v, CHaendlerData *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}


void CCatAttribData::SetValue(CString v, CPage *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}



void CCatAttribData::SetValue(CString v, CPageEx *it)
{
	if (value != v) {
		it->Modified = CUtil::GetModiTime();
		value = v;
		if (fp) fp->SetFilename(v);
	}
}



CString CCatAttribData::GetValue()
{
	return value;
}

CString CCatAttribData::GetValueDB()
{
	if (np->datatype == CCatAttribName::BDD_DTYPE::BDD_DATE) {
		
		if (!atoi(value)) return (CString) "0";

		CString x = value;  //z.B. 27.4.2001 -> 889439349395
		int p = x.Find(".");
		int day = atoi(x.Left(p));
		x = x.Right(x.GetLength() - p - 1);
		p = x.Find(".");
		int month = atoi(x.Left(p));
		x = x.Right(x.GetLength() - p - 1);
		int year = atoi(x);

		// Falls Datum nicht korrekt, hier eine Meldung ausgeben und zurückspringen.
		// Die Standard-Exception wäre sonst lediglich "Ungültiger Parameter"
		if (!day || !month || !year) {
			CString msg = "";
			msg.Format("Ungültiges Datum %s für Feld %s", value, this->name);
			AfxMessageBox(msg);
			return "0";
		}

		CTime time(year,month,day,0,0,0);
		__time64_t t = time.GetTime();
		x.Format("%ld",t);
		return x;
	}
	else return "'" + CUtil::HTMLConvDB(value) + "'";
}

void CCatAttribData::Clone(CCatAttribData *d, COrderItem *it) {
	 fp = d->fp;
	 Modified = d->Modified;
	 name = d->name;
	 np = d->np;
	 value =  d->value;
	 autogenimg = d->autogenimg;
	 autogenimg_srcfile = d->autogenimg_srcfile;
	 autogenimg_srcmd5 = d->autogenimg_srcmd5;
}

void CCatAttribData::Serialize( CArchive& ar)
{
	if( ar.IsStoring( ) )
	{
		ar << value;
		ar << np->name;
		if (fp) {
			ar << fp->Modified;
			ar << fp->getAutoGenImg();
			ar << fp->getAutoGenImgSrcFile();
			ar << fp->getAutoGenImgSrcMD5();
		} else {
			CString empty = "";
			ar << FALSE;
			ar << FALSE;
			ar << empty;
			ar << empty;
		}
	}
	else
	{
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		ar >> value;
		ar >> name;
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 144) {
			ar >> Modified;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 159) {
			ar >> autogenimg;
			ar >> autogenimg_srcfile;
			ar >> autogenimg_srcmd5;
		}
	}
}

///////////////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( CCatAttribName, CObject, VERSIONABLE_SCHEMA | SCHEMA)


CString CCatAttribName::GetSQLType(CShop::db_vendor dbVendor)
{
	switch (datatype) {
	case BDD_DATE:		return (CString) "INT";
	case BDD_FILEIMG:
	case BDD_FILEHTML:
	case BDD_FILEMEDIA:	return (CString) "VARCHAR(255)";
	case BDD_TEXTLONG:
	case INT_TEXTLONG:	if (dbVendor == CShop::SQLSRV)
							return (CString) "VARCHAR(7800)";
						else return (CString) "LONGTEXT";

	case  INT_INT:		return (CString) "INT";
	case  INT_TEXT25:   return (CString) "CHAR(25)";
	case  INT_TEXT40:   return (CString) "CHAR(40)";

	default: return (CString) "VARCHAR(255)";
	}
}

CCatAttribName::CCatAttribName()
{
	datatype=BDD_TEXTNUM;
	size = 50;
	visible = FALSE;
	order = 0;
	sorttype = dtSTRING;
	use_in_subitems = FALSE;
}

CCatAttribName::~CCatAttribName()
{}

void CCatAttribName::SetSortType(BDD_DTYPE dt) {
	switch (dt) {
	case BDD_TEXTNUM: sorttype = dtSTRING; break; 
	case BDD_DATE: sorttype = dtDATE; break;
	default:
		sorttype = dtSTRING;

	}
}

void CCatAttribName::Serialize( CArchive& ar )
{
	if( ar.IsStoring() ) {
			ar << name;
			ar << extname;
			int i; i= (int) datatype;
			ar << i;
			i= (int) sorttype;
			ar << i;
			ar << size;
			ar << visible;
			ar << order;
			ar << use_in_subitems;
	}
	else
	{
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) ((CIstoolApp*) AfxGetApp())->DocVersion = nVersion;
		ar >> name;
		ar >> extname;
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 125) {
			int i;ar >> i; datatype = (BDD_DTYPE) i;
			ar >> i; sorttype = (EDataType) i;
			ar >> size;
			ar >> visible;
			ar >> order;
		}
		if (((CIstoolApp*) AfxGetApp())->DocVersion >= 129) {
			ar >> use_in_subitems;
		}
		// wg neuer Datentypen
		if (((CIstoolApp*) AfxGetApp())->DocVersion < 145) {
			if (datatype == INT_DATE) {
				datatype = INT_TEXTLONG;
			}
		}
	}
}

BOOL CCatAttribName::UniqueBDName(CString m_name) {
	// üeberprüfen, ob Name schon vorhanden
	BOOL found = FALSE;
	//COrderList
	POSITION np = COrderList::extra_attrib_name.GetHeadPosition();
	while(np) {
 		CCatAttribName *an = COrderList::extra_attrib_name.GetAt(np); 
		if (m_name==an->name) {
			found = TRUE; break;
		}
		COrderList::extra_attrib_name.GetNext(np);
	}
	//CUserData	
	np = CUserData::extra_attrib_name.GetHeadPosition();
	while(np) {
 		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(np); 
		if (m_name==an->name) {
			found = TRUE; break;
		}
		CUserData::extra_attrib_name.GetNext(np);
	}
	//COrderItem
	np = COrderItem::extra_attrib_name.GetHeadPosition();
	while(np) {
 		CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(np); 
		if (m_name==an->name) {
			found = TRUE; break;
		}
		COrderItem::extra_attrib_name.GetNext(np);
	}
	//CItem
	np = CItem::extra_attrib_name.GetHeadPosition();
	while(np) {
 		CCatAttribName *an = CItem::extra_attrib_name.GetAt(np); 
		if (m_name==an->name) {
			found = TRUE; break;
		}
		CItem::extra_attrib_name.GetNext(np);
	}
	//CItemEx
	np = CItemEx::extra_attrib_name.GetHeadPosition();
	while(np) {
 		CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(np); 
		if (m_name==an->name) {
			found = TRUE; break;
		}
		CItemEx::extra_attrib_name.GetNext(np);
	}
	//CHaendlerData
	np = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while(np) {
 		CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(np); 
		if (m_name==an->name) {
			found = TRUE; break;
		}
		CHaendlerData::extra_attrib_name.GetNext(np);
	}
	return !found;
}

