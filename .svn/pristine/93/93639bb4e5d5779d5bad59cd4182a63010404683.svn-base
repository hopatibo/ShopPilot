#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "util.h"
#include "catobj.h"
#include "catattrib.h"
#include "pilotini.h"

#include ".\dbdefines.h"




CDBDefines::CDBDefines()
{
	ol2 = CUtil::LicenseGetOL2(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey);

	tableCreateAttribs = Cpilotini::GetProjectProfileString("database","default-charset");
	prefix = CUtil::GetTablePrefix(pISTOOLDOC);

	defineADFORM();
	defineGLOBALS();
	defineISCAT();
	if (ol2) defineISCAT(true, "ISCATOL");
	defineITEM();
	if (ol2) defineITEM(true, "ITEMOL");
	defineKIP(); // Hiervon gibt es keine OL-Variante
	//if (ol2) defineKIP(true, "KIPOL");
	defineLIST();
	if (ol2) defineLIST(true, "LISTOL");
	defineMERCH();
	defineMERPAY();
	defineOITEMS();
	defineOLIST();
	defineORDERS();
	definePAGE();
	if (ol2) definePAGE(true, "PAGEOL");
	definePAYADD();
	definePSCAT();
	if (ol2) definePSCAT(true, "PSCATOL");
	defineSHOPLOG();
	defineSITM();
	if (ol2) defineSITM(true, "SITMOL");
	defineSITSCAT();
	if (ol2) defineSITSCAT(true, "SITSCATOL");
	defineSTATICURLS();
	defineSYNONYME();
	defineUDFORM();
	defineADR();
	defineUSR();
	defineUSRDYN();
	defineNOTIFY();

	if (pISTOOLDOC->m_shop.dra_items) {
		this->getTableByName("ITEM")->doNotReplicate = true;
		this->getTableByName("SITM")->doNotReplicate = true;
		this->getTableByName("ISCAT")->doNotReplicate = true;
		this->getTableByName("SITSCAT")->doNotReplicate = true;
	}
	if (pISTOOLDOC->m_shop.dra_lists) {
		this->getTableByName("LIST")->doNotReplicate = true;
	}
	if (pISTOOLDOC->m_shop.dra_orders) {
		this->getTableByName("ORDERS")->doNotReplicate = true;
		this->getTableByName("OITEMS")->doNotReplicate = true;
	}
	if (pISTOOLDOC->m_shop.dra_pages) {
		this->getTableByName("PAGE")->doNotReplicate = true;
		this->getTableByName("PSCAT")->doNotReplicate = true;
	}
	if (pISTOOLDOC->m_shop.dra_user) {
		this->getTableByName("USR")->doNotReplicate = true;
	}
	if (pISTOOLDOC->m_shop.dra_kip) {
		this->getTableByName("KIP")->doNotReplicate = true;
	}
	if (pISTOOLDOC->m_shop.dra_address) {
		this->getTableByName("ADR")->doNotReplicate = true;
	}
}

CDBDefines::~CDBDefines(void)
{
	while (this->tableDefs.GetCount()) {
		delete this->tableDefs.RemoveTail();
	}
}

void CDBDefines::defineADFORM(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "ADFORM" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* ADFORM ***************/
	/************************************/
	CDBDefTable* ADFORM = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	ADFORM->addColumn("FORMID", "INT", false);
	ADFORM->addColumn("PGID", "INT", false);
	ADFORM->addColumn("TYPE", "INT");
	ADFORM->addColumn("TARGETOPERATION", "CHAR(32)");
	ADFORM->addColumn("TARGETTABLE", "CHAR(32)");
	ADFORM->addColumn("TAREGTWHERE", "VARCHAR(100)");
	ADFORM->addColumn("MAIL_SUBJ", "VARCHAR(100)");
	ADFORM->addColumn("MERCH_MTEMPL", "VARCHAR(100)");
	ADFORM->addColumn("CUST_MTEMPL", "VARCHAR(100)");
	ADFORM->addColumn("NEXTPGID", "INT");
		
	cols.RemoveAll();
	cols.Add("FORMID");
	ADFORM->addIndex("AFORMIDPK", cols, true);
	
	this->tableDefs.AddTail(ADFORM);
}
void CDBDefines::defineGLOBALS(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "GLOBALS" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* GLOBALS ***************/
	/************************************/
	CDBDefTable* GLOBALS = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	GLOBALS->addColumn("KEYWORD", "CHAR(80)", false);
	GLOBALS->addColumn("CLASS", "CHAR(80)", false);
	GLOBALS->addColumn("TXTVAL", "LONGTEXT");
	GLOBALS->addColumn("INTVAL", "INTEGER");
	
		
	cols.RemoveAll();
	cols.Add("KEYWORD");
	cols.Add("CLASS");
	GLOBALS->addIndex("GLOBALSPK", cols, true);
	
	this->tableDefs.AddTail(GLOBALS);
}
void CDBDefines::defineISCAT(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "ISCAT" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* ISCAT ****************/
	/************************************/
	CDBDefTable* ISCAT = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 
	if(ol2) ISCAT->doNotReplicate = TRUE;

	ISCAT->addColumn("ITEMID", "CHAR(40)", false);
	ISCAT->addColumn("SCID", "INT", false);
	ISCAT->addColumn("MODI", "INT");
	ISCAT->addColumn("BESTNR", "CHAR(25)");
	ISCAT->addColumn("PGID", "INT", false);
	ISCAT->addColumn("PRICE", "CHAR(25)");
	ISCAT->addColumn("STAFM1", "CHAR(10)");
	ISCAT->addColumn("STAFP1", "CHAR(25)");
	ISCAT->addColumn("STAFM2", "CHAR(10)");
	ISCAT->addColumn("STAFP2", "CHAR(25)");
	ISCAT->addColumn("STAFM3", "CHAR(10)");
	ISCAT->addColumn("STAFP3", "CHAR(25)");
	ISCAT->addColumn("STAFM4", "CHAR(10)");
	ISCAT->addColumn("STAFP4", "CHAR(25)");
	POSITION p = CItemEx::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CItemEx::extra_attrib_name.GetAt(p);
		ISCAT->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
		CItemEx::extra_attrib_name.GetNext(p);
	}
	
	if (!ol2) {
		cols.RemoveAll();
		cols.Add("ITEMID");
		cols.Add("SCID");
		cols.Add("PGID");
		ISCAT->addIndex("ISCATPK", cols, true);
	} else {
		ISCAT->addColumn("MERCHID", "CHAR(25)", false);	

		cols.RemoveAll();
		cols.Add("MERCHID");
		ISCAT->addIndex("MERIDX", cols, false);

		cols.RemoveAll();
		cols.Add("ITEMID");
		cols.Add("PGID");
		cols.Add("SCID");
		cols.Add("MERCHID");
		ISCAT->addIndex("ISCATPK", cols, true);

	}


	cols.RemoveAll();
	cols.Add("ITEMID");
	ISCAT->addIndex("ITEMIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("SCID");
	ISCAT->addIndex("SCIDIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("PGID");
	ISCAT->addIndex("PGIDIDX", cols, false);

	this->tableDefs.AddTail(ISCAT);
}
void CDBDefines::defineITEM(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "ITEM" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	
	/************************************/
	/************* ITEM *****************/
	/************************************/

	CDBDefTable* ITEM = new CDBDefTable(prefix + tblName, "", tableCreateAttribs);
	if(ol2) ITEM->doNotReplicate = TRUE;

	CString te1 = "";
	CString te2 = "";
	CString te3 = "";
	CString te4 = "";
	{
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
			/*if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
				benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
			}*/
			if (an->name == CString(DN_ERGAENZ1) )
				//te1 = an->GetSQLType((CShop::db_vendor) m_db_vend);
				te1 = an->GetSQLType(CShop::db_vendor::MySQL);
			if (an->name == CString(DN_ERGAENZ2) )
				//te2 = an->GetSQLType((CShop::db_vendor) m_db_vend);
				te2 = an->GetSQLType(CShop::db_vendor::MySQL);
			if (an->name == CString(DN_ERGAENZ3) )
				//te3 = an->GetSQLType((CShop::db_vendor) m_db_vend);
				te3 = an->GetSQLType(CShop::db_vendor::MySQL);
			if (an->name == CString(DN_ERGAENZ4) )
				//te4 = an->GetSQLType((CShop::db_vendor) m_db_vend);
				te4 = an->GetSQLType(CShop::db_vendor::MySQL);
			CItem::extra_attrib_name.GetNext(p);
		}
	}
	
	ITEM->addColumn("SID", "INT");
	ITEM->addColumn("PGID", "INT", false);
	ITEM->addColumn("ITEMID", "CHAR(40)", false);	
	ITEM->addColumn("DESCR", "VARCHAR(250)");
	ITEM->addColumn("PRICE", "CHAR(25)");
	ITEM->addColumn("IMG", "VARCHAR(120)");
	ITEM->addColumn("ZTEXT", "VARCHAR(255)");
	ITEM->addColumn("UST", "CHAR(2)");
	ITEM->addColumn("ERG1", te1);
	ITEM->addColumn("ERG2", te2);
	ITEM->addColumn("LIST1", "CHAR(250)");
	ITEM->addColumn("LIST2", "CHAR(250)");
	ITEM->addColumn("TEMPL", "VARCHAR(250)");
	ITEM->addColumn("DIMG", "VARCHAR(120)");
	ITEM->addColumn("DETAIL", "LONGTEXT");
	ITEM->addColumn("ERG3", te3);
	ITEM->addColumn("ERG4", te4);
	ITEM->addColumn("STAFM1", "CHAR(25)");
	ITEM->addColumn("STAFP1", "CHAR(25)");
	ITEM->addColumn("STAFM2", "CHAR(25)");
	ITEM->addColumn("STAFP2", "CHAR(25)");
	ITEM->addColumn("STAFM3", "CHAR(25)");
	ITEM->addColumn("STAFP3", "CHAR(25)");
	ITEM->addColumn("STAFM4", "CHAR(25)");
	ITEM->addColumn("STAFP4", "CHAR(25)");
	ITEM->addColumn("XISLINK", "INT");
	ITEM->addColumn("XCREATED", "INT");
	ITEM->addColumn("XMODIFIED", "INT");
	ITEM->addColumn("SEOURL", "VARCHAR(250)", false, "");
	
	{
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
			if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
				//benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
				ITEM->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
			}
			CItem::extra_attrib_name.GetNext(p);
		}
	}

	if (!ol2) {
		cols.RemoveAll();
		cols.Add("ITEMID");
		cols.Add("PGID");
		ITEM->addIndex("PGITEMIDX", cols, true);
	} else {
		ITEM->addColumn("MERCHID", "CHAR(25)", false);	
		// Gleiche Artikelnummer für versch. Händler
		// Artikel kommt nur einmal im Katalog vor
		cols.RemoveAll();
		cols.Add("MERCHID");
		ITEM->addIndex("PGITEMIDX", cols);

		cols.RemoveAll();
		cols.Add("ITEMID");
		cols.Add("PGID");
		cols.Add("MERCHID");
		ITEM->addIndex("PGITEMMERIDX", cols, true);
	}

	cols.RemoveAll();
	cols.Add("ITEMID");
	ITEM->addIndex("ITEMIDX", cols);

	cols.RemoveAll();
	cols.Add("PGID");
	ITEM->addIndex("PGIDIDX", cols);

	cols.RemoveAll();
	cols.Add("SID");
	ITEM->addIndex("ITSIDIDX", cols);

	this->tableDefs.AddTail(ITEM);

}
void CDBDefines::defineKIP(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "KIP" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	
	/************************************/
	/************* KIP ******************/
	/************************************/

	CDBDefTable* KIP = new CDBDefTable(prefix + tblName, "", tableCreateAttribs);

	KIP->addColumn("ITEMID", "CHAR(40)", false);
	KIP->addColumn("KUNDENNR", "CHAR(40)", false);
	KIP->addColumn("USERITEM", "INT"); // Artikel exklusiv für einen Kunden
	KIP->addColumn("PRICE", "CHAR(25)");
	KIP->addColumn("STAFM1", "CHAR(10)");
	KIP->addColumn("STAFP1", "CHAR(25)");
	KIP->addColumn("STAFM2", "CHAR(10)");
	KIP->addColumn("STAFP2", "CHAR(25)");
	KIP->addColumn("STAFM3", "CHAR(10)");
	KIP->addColumn("STAFP3", "CHAR(25)");
	KIP->addColumn("STAFM4", "CHAR(10)");
	KIP->addColumn("STAFP4", "CHAR(25)");
	
	cols.RemoveAll();
	cols.Add("ITEMID");
	cols.Add("KUNDENNR");
	KIP->addIndex("KIPPK", cols, true);

	cols.RemoveAll();
	cols.Add("ITEMID");
	KIP->addIndex("ITEMIDX", cols);

	cols.RemoveAll();
	cols.Add("KUNDENNR");
	KIP->addIndex("KUNDENNRIDX", cols);

	cols.RemoveAll();
	cols.Add("USERITEM");
	KIP->addIndex("USERITEMIDX", cols);

	this->tableDefs.AddTail(KIP);


}
void CDBDefines::defineLIST(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "LIST" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* LIST *****************/
	/************************************/
	CDBDefTable* LIST = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 
	if(ol2) LIST->doNotReplicate = TRUE;

	LIST->addColumn("LIID", "CHAR(250)");
	LIST->addColumn("DESCR", "LONGTEXT");
	
	if (ol2) {
		LIST->addColumn("MERCHID", "CHAR(25)", false);
	}
	
	if (ol2) {
		cols.RemoveAll();
		cols.Add("LIID");
		cols.Add("MERCHID");
		LIST->addIndex("LIIDIDX", cols, true);
	} else {
		cols.RemoveAll();
		cols.Add("LIID");
		LIST->addIndex("LIIDIDX", cols, true);
	}
	
	this->tableDefs.AddTail(LIST);
}
void CDBDefines::defineMERCH(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "MERCH" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* MERCH ****************/
	/************************************/
	CDBDefTable* MERCH = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	MERCH->addColumn("ID", "CHAR(40)", false);
	MERCH->addColumn("EMAIL", "VARCHAR(80)");
	MERCH->addColumn("EMAILREPLY", "VARCHAR(80)");
	MERCH->addColumn("MERCH_ACK", "VARCHAR(100)");
	MERCH->addColumn("EMAIL2", "VARCHAR(80)");
	MERCH->addColumn("MERCH_ACK2", "VARCHAR(100)");
	MERCH->addColumn("FORMEMAIL", "VARCHAR(80)");
	MERCH->addColumn("CUST_ACK", "VARCHAR(100)");
	MERCH->addColumn("LOGO", "VARCHAR(100)");
	MERCH->addColumn("NAME", "VARCHAR(100)");
	MERCH->addColumn("URL", "VARCHAR(100)");
	MERCH->addColumn("ZUSTATZ", "VARCHAR(255)");
	MERCH->addColumn("CSUBJ", "VARCHAR(255)");
	MERCH->addColumn("MSUBJ", "VARCHAR(255)");
	MERCH->addColumn("STANDARD", "CHAR(2)");
	MERCH->addColumn("SUBC", "CHAR(40)");
	MERCH->addColumn("RIANZ", "INT");
	MERCH->addColumn("RSATZ", "CHAR(10)");
	MERCH->addColumn("RTEXT", "CHAR(80)");
	MERCH->addColumn("RAB", "CHAR(10)");
	MERCH->addColumn("VKIANZ", "INT");
	MERCH->addColumn("VKBET", "CHAR(20)");
	MERCH->addColumn("VKTEXT", "CHAR(60)");
	MERCH->addColumn("VKBIS", "CHAR(20)");
	MERCH->addColumn("MKIANZ", "INT");
	MERCH->addColumn("MKBET", "CHAR(20)");
	MERCH->addColumn("MKTEXT", "CHAR(60)");
	MERCH->addColumn("MKBIS", "CHAR(20)");
	MERCH->addColumn("DEFUSER", "CHAR(20)");
	MERCH->addColumn("ZKIANZ", "INT");
	MERCH->addColumn("BDVORL", "VARCHAR(255)");
	MERCH->addColumn("USTINAZ", "INT");
	MERCH->addColumn("NETTO", "INT");
	MERCH->addColumn("IMPDATEI", "CHAR(80)");
	MERCH->addColumn("IMPRESSUM", "LONGTEXT");
	
	POSITION p = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			MERCH->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
		}
		CHaendlerData::extra_attrib_name.GetNext(p);
	}
		
	cols.RemoveAll();
	cols.Add("ID");
	MERCH->addIndex("MERCHIDX", cols, true);
	
	this->tableDefs.AddTail(MERCH);
}
void CDBDefines::defineMERPAY(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "MERPAY" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* MERPAY ***************/
	/************************************/
	CDBDefTable* MERPAY = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	MERPAY->addColumn("MID", "CHAR(25)", false);
	MERPAY->addColumn("PID", "INT", false);
		
	cols.RemoveAll();
	cols.Add("MID");
	cols.Add("PID");
	MERPAY->addIndex("MERPAYPK", cols, true);
	
	this->tableDefs.AddTail(MERPAY);
}
void CDBDefines::defineOITEMS(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "OITEMS" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* OITEMS ***************/
	/************************************/
	CDBDefTable* OITEMS = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	OITEMS->addColumn("ITEMID", "CHAR(40)", false);
	OITEMS->addColumn("ITEMLIST1", "INT");
	OITEMS->addColumn("ITEMLIST2", "INT");
	OITEMS->addColumn("POSITION", "INT");
	OITEMS->addColumn("ITEMMEMO1", "VARCHAR(255)");
	OITEMS->addColumn("ITEMMEMO2", "VARCHAR(255)");
	OITEMS->addColumn("COUNT", "INT");
	OITEMS->addColumn("PRICE", "INT");
	OITEMS->addColumn("OTIME", "INT");
	OITEMS->addColumn("SESSIONID", "CHAR(25)");
	OITEMS->addColumn("STATUS", "INT");
	OITEMS->addColumn("ORDERNR", "INT");

	POSITION p = COrderList::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = COrderList::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			OITEMS->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
		}
		COrderList::extra_attrib_name.GetNext(p);
	}

	cols.RemoveAll();
	cols.Add("ITEMID");
	OITEMS->addIndex("OITITEMIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("SESSIONID");
	OITEMS->addIndex("OITSESSIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("ORDERNR");
	OITEMS->addIndex("OITORDEIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("ORDERNR");
	cols.Add("ITEMID");
	cols.Add("ITEMLIST1");
	cols.Add("ITEMLIST2");
	cols.Add("POSITION");
	OITEMS->addIndex("OITOTIMIDX", cols, true);
	
	
	this->tableDefs.AddTail(OITEMS);
}
void CDBDefines::defineOLIST(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "OLIST" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* OLIST ****************/
	/************************************/
	CDBDefTable* OLIST = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	OLIST->addColumn("ITEMID", "CHAR(40)", false);
	OLIST->addColumn("KUNDENNR", "CHAR(40)", false);
	OLIST->addColumn("SCID", "INT", false);
	OLIST->addColumn("MERCHID", "CHAR(25)", false);
	OLIST->addColumn("OTIME", "INT");
	
	cols.RemoveAll();
	cols.Add("ITEMID");
	OLIST->addIndex("OLITEMIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("KUNDENNR");
	OLIST->addIndex("OLKDNRIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("ITEMID");
	cols.Add("KUNDENNR");
	OLIST->addIndex("OLITKDNRIDX", cols, true);
	
	
	
	this->tableDefs.AddTail(OLIST);
}
void CDBDefines::defineORDERS(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "ORDERS" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* ORDERS ***************/
	/************************************/
	CDBDefTable* ORDERS = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	ORDERS->addColumn("SAVECART", "LONGTEXT");

	POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
		if (an->datatype < CCatAttribName::BDD_MAX) { 
			// benutzerdef. Felder
			ORDERS->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
		} else {
			// Standardfelder
			ORDERS->addColumn(an->colname, an->GetSQLType(CShop::db_vendor::MySQL));
		}
		COrderItem::extra_attrib_name.GetNext(p);
	}

	p = CUserData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			ORDERS->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
		}
		CUserData::extra_attrib_name.GetNext(p);
	}
	
	cols.RemoveAll();
	cols.Add("KUNDENNR");
	ORDERS->addIndex("ORDKDNRIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("SESSIONID");
	ORDERS->addIndex("ORDSESSIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("OTIME");
	ORDERS->addIndex("ORDOTIMIDX", cols, false);

	cols.RemoveAll();
	cols.Add("ORDERNR");
	ORDERS->addIndex("ORDORDNIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("SESSIONID");
	cols.Add("ORDERNR");
	ORDERS->addIndex("ORDSETIIDX", cols, true);
	
	this->tableDefs.AddTail(ORDERS);
}
void CDBDefines::definePAGE(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "PAGE" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* PAGE *****************/
	/************************************/
	CDBDefTable* PAGE = new CDBDefTable(prefix + tblName, "", tableCreateAttribs);
	if(ol2) PAGE->doNotReplicate = TRUE;
	
	PAGE->addColumn("SID", "INT");
	PAGE->addColumn("PGID", "INT", false);
	PAGE->addColumn("PPGID", "INT");
	PAGE->addColumn("DESCR", "LONGTEXT");
	PAGE->addColumn("TITLE", "VARCHAR(250)");
	PAGE->addColumn("ICON", "VARCHAR(250)");
	PAGE->addColumn("IMG", "VARCHAR(250)");
	PAGE->addColumn("TEMPL", "VARCHAR(250)");
	PAGE->addColumn("SEOURL", "VARCHAR(250)", false, "");
	PAGE->addColumn("XCREATED", "INT");
	PAGE->addColumn("XMODIFIED", "INT");

	{
		POSITION p = CPage::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = CPage::extra_attrib_name.GetAt(p);
			if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
				//benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
				PAGE->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
			}
			CPage::extra_attrib_name.GetNext(p);
		}
	}
	
	if (ol2) {
		PAGE->addColumn("MERCHID", "CHAR(25)", false);
	}

	if (!ol2) {
		cols.RemoveAll();
		cols.Add("PGID");
		PAGE->addIndex("PGIDIDX", cols, true);
	} else {
		cols.RemoveAll();
		cols.Add("PGID");
		PAGE->addIndex("PGIDIDX", cols, false);

		cols.RemoveAll();
		cols.Add("PGID");
		cols.Add("MERCHID");
		PAGE->addIndex("MERPGIDIDX", cols, true);

		cols.RemoveAll();
		cols.Add("PGID");
		PAGE->addIndex("MERIDIDX", cols, false);
	}

	this->tableDefs.AddTail(PAGE);
}
void CDBDefines::definePAYADD(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "PAYADD" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* PAYADD ***************/
	/************************************/
	CDBDefTable* PAYADD = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	PAYADD->addColumn("PAYID", "INT", false);
	PAYADD->addColumn("SID", "INT", false);
	PAYADD->addColumn("ZSCODE", "INT", false);
	PAYADD->addColumn("NAME", "VARCHAR(255)");
	PAYADD->addColumn("FORM", "VARCHAR(255)");
	PAYADD->addColumn("CUSTACK", "VARCHAR(255)");
	PAYADD->addColumn("PRICE", "CHAR(25)");
	PAYADD->addColumn("PRICELIMIT", "CHAR(25)");
	PAYADD->addColumn("PRICEAD", "CHAR(25)");
	PAYADD->addColumn("LANG", "INT");
	
		
	cols.RemoveAll();
	cols.Add("PAYID");
	PAYADD->addIndex("PAYADDPK", cols, true);
	
	this->tableDefs.AddTail(PAYADD);
}
void CDBDefines::definePSCAT(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "PSCAT" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* PSCAT ****************/
	/************************************/
	CDBDefTable* PSCAT = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 
	if(ol2) PSCAT->doNotReplicate = TRUE;

	PSCAT->addColumn("PGID", "INT", false);
	PSCAT->addColumn("SCID", "INT", false);
	PSCAT->addColumn("TEMPL", "VARCHAR(250)");
	PSCAT->addColumn("DESCR", "VARCHAR(250)");
	PSCAT->addColumn("TITLE", "VARCHAR(250)");
	


	{
		POSITION p = CPage::extra_attrib_name.GetHeadPosition();  // gleiche Spalten wie CPage
		while (p) {
			CCatAttribName *an = CPage::extra_attrib_name.GetAt(p);
			if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
				//benutzerfelder += ", " + an->name + " " + an->GetSQLType((CShop::db_vendor) m_db_vend);
				PSCAT->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
			}
			CPage::extra_attrib_name.GetNext(p);
		}
	}



	if (ol2) {
		PSCAT->addColumn("MERCHID", "CHAR(25)", false);
	}

	if (ol2) {
		cols.RemoveAll();
		cols.Add("PGID");
		cols.Add("SCID");
		cols.Add("MERCHID");
		PSCAT->addIndex("PSCATPKOL", cols, true);
	}
	
	
	cols.RemoveAll();
	cols.Add("PGID");
	cols.Add("SCID");
	PSCAT->addIndex("PSCATPK", cols, true);
	
	cols.RemoveAll();
	cols.Add("PGID");
	PSCAT->addIndex("PGIDX", cols, false);
	
	cols.RemoveAll();
	cols.Add("SCID");
	PSCAT->addIndex("SCIDIDX", cols, false);
	
	
	this->tableDefs.AddTail(PSCAT);
}
void CDBDefines::defineSHOPLOG(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "SHOPLOG" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* SHOPLOG **************/
	/************************************/
	CDBDefTable* tSHOPLOG = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	tSHOPLOG->addColumn("ID", "INT", false, "0", true); // autoinc
	tSHOPLOG->addColumn("LTIME", "INT", false);
	tSHOPLOG->addColumn("TYPE", "CHAR(1)", false);
	tSHOPLOG->addColumn("CMD", "VARCHAR(255)");
	tSHOPLOG->addColumn("SESSION", "CHAR(32)", false);
	tSHOPLOG->addColumn("PARAMETER", "VARCHAR(255)");
	tSHOPLOG->addColumn("PRODCNT", "INT", true, "{NULL}");
	tSHOPLOG->addColumn("LIST1V", "INT", true, "{NULL}");
	tSHOPLOG->addColumn("LIST2V", "INT", true, "{NULL}");
	tSHOPLOG->addColumn("FOUNDITEMS", "INT");
	tSHOPLOG->addColumn("PROTOCOL", "CHAR(1)", false);
	tSHOPLOG->addColumn("BROWSER", "VARCHAR(255)");
	tSHOPLOG->addColumn("HID", "INT");
	tSHOPLOG->addColumn("KDNR", "CHAR(32)");
	tSHOPLOG->addColumn("WKPRODSUM", "DECIMAL(10,2)");
	tSHOPLOG->addColumn("ADSOURCE", "VARCHAR(255)");
	tSHOPLOG->addColumn("HOST", "VARCHAR(255)");
	
	cols.RemoveAll();
	cols.Add("ID");
	tSHOPLOG->addIndex("SHOPLOGPK", cols, true);
	
	this->tableDefs.AddTail(tSHOPLOG);
}
void CDBDefines::defineSITM(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "SITM" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* SITM *****************/
	/************************************/
	CDBDefTable* SITM = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 
	if(ol2) SITM->doNotReplicate = TRUE;


	SITM->addColumn("SID", "INT");
	SITM->addColumn("ITEMID", "CHAR(40)");
	SITM->addColumn("MITEMID", "CHAR(40)");
	SITM->addColumn("PRICE", "CHAR(25)");
	SITM->addColumn("DESCR", "VARCHAR(250)");
	SITM->addColumn("XCREATED", "INT");
	SITM->addColumn("XMODIFIED", "INT");
	{
		POSITION p = CItem::extra_attrib_name.GetHeadPosition();
		while (p) {
			CCatAttribName *an = CItem::extra_attrib_name.GetAt(p);
			if(an->use_in_subitems) {
				if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
					SITM->addColumn(an->name, an->GetSQLType(), false, "");
				}
			}
			CItem::extra_attrib_name.GetNext(p);
		}
	}
	if (ol2) {
		SITM->addColumn("MERCHID", "CHAR(25)", false, "");
	}

	if (!ol2) {
		cols.RemoveAll();
		cols.Add("ITEMID");
		SITM->addIndex("SITEMIDX", cols, true);
	} else {
		cols.RemoveAll();
		cols.Add("ITEMID");
		cols.Add("MERCHID");
		SITM->addIndex("SITEMIDX", cols, true);

		cols.RemoveAll();
		cols.Add("MERCHID");
		SITM->addIndex("MERCHTEMIDX", cols, false);
	}

	cols.RemoveAll();
	cols.Add("MITEMID");
	SITM->addIndex("MITEMIDX", cols, false);
	
	this->tableDefs.AddTail(SITM);
}
void CDBDefines::defineSITSCAT(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "SITSCAT" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* SITSCAT **************/
	/************************************/
	CDBDefTable* SITSCAT = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	SITSCAT->addColumn("SID", "INT", false);
	SITSCAT->addColumn("ITEMID", "CHAR(40)", false);
	SITSCAT->addColumn("SCID", "INT", false);
	SITSCAT->addColumn("PRICE", "CHAR(25)");
	SITSCAT->addColumn("DESCR", "VARCHAR(250)");

	if (ol2) {
		SITSCAT->addColumn("MERCHID", "CHAR(25)", false);
	}
	
	if (ol2) {
		cols.RemoveAll();
		cols.Add("MERCHID");
		cols.Add("ITEMID");
		cols.Add("SCID");
		SITSCAT->addIndex("MERCHTEMIDX", cols, false);
	}
	
	cols.RemoveAll();
	cols.Add("ITEMID");
	cols.Add("SCID");
	SITSCAT->addIndex("SITSCATPK", cols, true);
	
	this->tableDefs.AddTail(SITSCAT);
}
void CDBDefines::defineSTATICURLS(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "STATICURLS" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* STATICURLS ***********/
	/************************************/
	CDBDefTable* STATICURLS = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	STATICURLS->addColumn("ITEMID", "VARCHAR(40)", false);
	STATICURLS->addColumn("PGID", "INTEGER", false);
	STATICURLS->addColumn("SUBPAGE", "INTEGER", false);
	STATICURLS->addColumn("SUBCATID", "INTEGER", false);
	STATICURLS->addColumn("XISLINK", "INTEGER", false);
	STATICURLS->addColumn("URL", "VARCHAR(255)", false);
	STATICURLS->addColumn("CMD", "VARCHAR(250)", false);
		
	cols.RemoveAll();
	cols.Add("ITEMID");
	cols.Add("PGID");
	cols.Add("SUBPAGE");
	cols.Add("SUBCATID");
	cols.Add("URL");
	STATICURLS->addIndex("STATICURLSPK", cols, true);
	
	cols.RemoveAll();
	cols.Add("CMD");
	STATICURLS->addIndex("IDX_CMD", cols, false);
	
	cols.RemoveAll();
	cols.Add("URL");
	STATICURLS->addIndex("IDX_URL", cols, false);
	
	this->tableDefs.AddTail(STATICURLS);
}
void CDBDefines::defineSYNONYME(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "SYNONYME" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* SYNONYME *************/
	/************************************/
	CDBDefTable* SYNONYME = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	SYNONYME->addColumn("KEYWORD", "CHAR(80)", false);
	SYNONYME->addColumn("SYNONYM", "VARCHAR(255)");
		
	cols.RemoveAll();
	cols.Add("KEYWORD");
	SYNONYME->addIndex("SYNONYMEPK", cols, true);
	
	this->tableDefs.AddTail(SYNONYME);
}
void CDBDefines::defineUDFORM(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "UDFORM" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* UDFORM ***************/
	/************************************/
	CDBDefTable* UDFORM = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	UDFORM->addColumn("FORMID", "INT", false);
	UDFORM->addColumn("PGID", "INT", false);
	UDFORM->addColumn("TYPE", "INT");
	UDFORM->addColumn("UDC", "VARCHAR(200)");
	UDFORM->addColumn("MAIL_SUBJ", "VARCHAR(200)");
	UDFORM->addColumn("MERCH_MTEMPL", "VARCHAR(200)");
	UDFORM->addColumn("CUST_MTEMPL", "VARCHAR(200)");
	UDFORM->addColumn("NEXTPGID", "INT");
	UDFORM->addColumn("ATYPE", "INT");
	UDFORM->addColumn("ATEMPL", "VARCHAR(200)");
	UDFORM->addColumn("CAPTCHA", "INT", false);
	
	
		
	cols.RemoveAll();
	cols.Add("FORMID");
	UDFORM->addIndex("UFORMIDPK", cols, true);
	
	this->tableDefs.AddTail(UDFORM);
}

void CDBDefines::defineADR(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "ADR" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* ADR ******************/
	/************************************/
	CDBDefTable* ADR = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	ADR->addColumn("ADDRESSNR", "CHAR(25)");
	ADR->addColumn("KUNDENNR", "CHAR(40)");
	ADR->addColumn("ADRTYPE", "INT");
	ADR->addColumn("ANMERK", "VARCHAR(200)");
	ADR->addColumn("ANREDE", "VARCHAR(80)");
	ADR->addColumn("VORNAME", "VARCHAR(80)");
	ADR->addColumn("NAME", "VARCHAR(80)");
	ADR->addColumn("FIRMA", "VARCHAR(80)");
	ADR->addColumn("ORT", "VARCHAR(80)");
	ADR->addColumn("PLZ", "VARCHAR(80)");
	ADR->addColumn("STRASSE", "VARCHAR(80)");
	ADR->addColumn("EMAIL", "VARCHAR(80)");
	ADR->addColumn("TEL", "VARCHAR(80)");
	ADR->addColumn("FAX", "VARCHAR(80)");
	ADR->addColumn("LKZ", "VARCHAR(80)");
	ADR->addColumn("ZUSATZ", "VARCHAR(80)");
	
	POSITION p = CAddressData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CAddressData::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			ADR->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
		}
		CAddressData::extra_attrib_name.GetNext(p);
	}

	cols.RemoveAll();
	cols.Add("ADDRESSNR");
	ADR->addIndex("ADRIDIDX", cols, true);

	cols.RemoveAll();
	cols.Add("KUNDENNR");
	ADR->addIndex("KDNRIDX", cols, false);

	this->tableDefs.AddTail(ADR);
}


void CDBDefines::defineUSR(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "USR" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* USR ******************/
	/************************************/
	CDBDefTable* USR = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	USR->addColumn("HAENDLERID", "CHAR(40)");
	USR->addColumn("KUNDENNR", "CHAR(40)");
	USR->addColumn("LOGIN", "VARCHAR(255)", false);
	USR->addColumn("PASSWORD", "VARCHAR(255)");
	USR->addColumn("ANMERK", "VARCHAR(200)");
	USR->addColumn("ANREDE", "VARCHAR(80)");
	USR->addColumn("VORNAME", "VARCHAR(80)");
	USR->addColumn("NAME", "VARCHAR(80)");
	USR->addColumn("FIRMA", "VARCHAR(80)");
	USR->addColumn("ORT", "VARCHAR(80)");
	USR->addColumn("PLZ", "VARCHAR(80)");
	USR->addColumn("STRASSE", "VARCHAR(80)");
	USR->addColumn("EMAIL", "VARCHAR(80)");
	USR->addColumn("TEL", "VARCHAR(80)");
	USR->addColumn("FAX", "VARCHAR(80)");
	USR->addColumn("LKZ", "VARCHAR(80)");
	USR->addColumn("RABATT", "CHAR(10)");
	USR->addColumn("PFAKTOR", "CHAR(10)");
	USR->addColumn("MODITIME", "INT");
	USR->addColumn("XCREATED", "INT");
	USR->addColumn("XLOGIN", "INT");
	USR->addColumn("SUBC", "CHAR(10)");
	USR->addColumn("CTYPE", "INT");
	
	POSITION p = CUserData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			USR->addColumn(an->name, an->GetSQLType(CShop::db_vendor::MySQL), false, "");
		}
		CUserData::extra_attrib_name.GetNext(p);
	}
	
	cols.RemoveAll();
	cols.Add("KUNDENNR");
	USR->addIndex("KDNRIDX", cols, true);
	
	cols.RemoveAll();
	cols.Add("LOGIN");
	USR->addIndex("LOGINIDX", cols, false);
	
	if (ol2) {
		cols.RemoveAll();
		cols.Add("HAENDLERID");
		USR->addIndex("HAENDLERIDX", cols, false);
	}

	this->tableDefs.AddTail(USR);
}
void CDBDefines::defineUSRDYN(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "USRDYN" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* USRDYN ***************/
	/************************************/
	CDBDefTable* USRDYN = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	USRDYN->addColumn("KUNDENNR", "CHAR(50)", false); // Bez. KUNDENNR falsch ist LOGIN
	USRDYN->addColumn("COUNT", "INT");
	USRDYN->addColumn("PRICE", "INT");
	USRDYN->addColumn("RES1", "CHAR(25)");
	USRDYN->addColumn("SESSIONID", "CHAR(25)");
	USRDYN->addColumn("CTIME", "INT");
	
	cols.RemoveAll();
	cols.Add("KUNDENNR");
	USRDYN->addIndex("UDYKDNRIDX", cols, false);
	
	this->tableDefs.AddTail(USRDYN);
}

void CDBDefines::defineNOTIFY(bool ol2, CString ol2TableName) {
	CString tblName = (!ol2 ? "NOTIFY" : ol2TableName);
	CStringArray cols; // Für Index-Cols
	/************************************/
	/************* NOTIFY ***************/
	/*speichert gewünschte Benachrichtigungen*/
	CDBDefTable* NOTIFY = new CDBDefTable(prefix + tblName, "", tableCreateAttribs); 

	NOTIFY->addColumn("ID", "INT", false,"{undef}",true); // PK autoinc
	NOTIFY->addColumn("KUNDENNR", "CHAR(40)"); // Benutzername
	NOTIFY->addColumn("EMAIL", "VARCHAR(80)",false);
	NOTIFY->addColumn("TYPE", "INT"); // Welche Art von Notifcation
	NOTIFY->addColumn("ITEMID", "CHAR(40)"); //Argumente zum Überprüfen der Bedingung
	NOTIFY->addColumn("ARG2", "VARCHAR(255)");
	NOTIFY->addColumn("ARG3", "VARCHAR(255)");
	NOTIFY->addColumn("FIRED","INT");			// Ist schon ausgelöst (keine Mail mehr)
	NOTIFY->addColumn("ONETIME", "INT");         // Wird nach einmal Auslösen gelöscht 
	
	cols.RemoveAll();
	cols.Add("ID");
	NOTIFY->addIndex("NOTIFYIDPK", cols, true);
	cols.RemoveAll();
	cols.Add("KUNDENNR");
	NOTIFY->addIndex("NOTIFYKDNRIDX", cols, false);
	cols.RemoveAll();
	cols.Add("ITEMID");
	NOTIFY->addIndex("NOTIFYITEMIDIDX", cols, false);
	cols.RemoveAll();
	cols.Add("ITEMID");
	cols.Add("KUNDENNR");
	NOTIFY->addIndex("NOTIFYITEMKDIDX", cols, true); // Pro Kunde und Artikel nur ein Eintrag
	
	
	this->tableDefs.AddTail(NOTIFY);
}

// Rückgabe TRUE --> gültige Werte gefunden 
bool CDBDefines::GetDataType(CCatAttribName *pAtt, CString &ival, CString &text) {
	ival = "0";
	text = "";
	if (pAtt->datatype < CCatAttribName::BDD_MAX) {
		if (pAtt->datatype == CCatAttribName::BDD_TEXTNUM)
			text= "TEXTNUM"; ival = "0"; 
		if (pAtt->datatype == CCatAttribName::BDD_DATE)
			text= "DATE"; ival = "1";
		if (pAtt->datatype == CCatAttribName::BDD_FILEIMG)
			text= "FILE_IMG"; ival = "2";
		if (pAtt->datatype == CCatAttribName::BDD_FILEHTML)
			text= "FILE_HTML"; ival = "3";
		if (pAtt->datatype == CCatAttribName::BDD_FILEMEDIA)
			text= "FILE_MEDIA"; ival = "4";
		if (pAtt->datatype == CCatAttribName::BDD_TEXTLONG)
			text= "TEXTLONG"; ival = "5";
		return true;
	}
	else 
		return false;
}

int CDBDefines::getInsertStmtsGLOBAL(CStringArray& outStatements) {
	outStatements.RemoveAll();

	outStatements.Add("DELETE FROM " + prefix + "GLOBALS");

	// Datentyp der benutzerdefinierte Felder für Artikel
	POSITION pos = CItem::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = CItem::extra_attrib_name.GetAt(pos);
		CString text,ival;
		if (GetDataType(pAtt,ival,text)) {

			outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL) VALUES ('"
				      + pAtt->name + "','UDF_ITEM','" + text + "'," + ival+ ")");

			if(pAtt->use_in_subitems) {
			// Datentyp der bdef Felder für Varianten falls benutzt
			outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + pAtt->name + "','UDF_SUBITEM','" + text + "'," + ival+ ")");
			}

		}
		CItem::extra_attrib_name.GetNext(pos);
	}

	// Datentyp der benutzerdefinierte Felder für Kunden
	pos = CUserData::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = CUserData::extra_attrib_name.GetAt(pos);
		CString text,ival;
		if (GetDataType(pAtt,ival,text)) {

			outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + pAtt->name + "','UDF_USER','" + text + "'," + ival+ ")");
		}
		CUserData::extra_attrib_name.GetNext(pos);
	}

	// Datentyp der benutzerdefinierte Felder für Bestellungen
	pos = COrderItem::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = COrderItem::extra_attrib_name.GetAt(pos);
		CString text,ival;
		if (GetDataType(pAtt,ival,text)) {

			outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + pAtt->name + "','UDF_ORDER','" + text + "'," + ival + ")");
		}
		COrderItem::extra_attrib_name.GetNext(pos);
	}

	// Datentyp der benutzerdefinierte Felder für Bestellpositionen
	pos = COrderList::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = COrderList::extra_attrib_name.GetAt(pos);
		CString text,ival;
		if (GetDataType(pAtt,ival,text)) {

			outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + pAtt->name + "','UDF_ORDERPOS','" + text + "'," + ival + ")");
		}
		COrderList::extra_attrib_name.GetNext(pos);
	}
	// Benutzerdefinierte Datenfelder für Händler
	pos = CHaendlerData::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = CHaendlerData::extra_attrib_name.GetAt(pos);
		CString text,ival;
		if (GetDataType(pAtt,ival,text)) {

			outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + pAtt->name + "','UDF_MERCHANT','" + text + "'," + ival + ")");
		}
		CHaendlerData::extra_attrib_name.GetNext(pos);
	}

	// Subkataloge
	POSITION p = pISTOOLDOC->mysubcatalogs.GetHeadPosition();
	CSubCatalog *firstsubcat = NULL;
	while (p) 
	{
		CSubCatalog *s = (CSubCatalog*) pISTOOLDOC->mysubcatalogs.GetAt(p);
		CString text,ival;
		ival.Format("%d",s->subcatid);
		text = s->langname;
		outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL ,INTVAL) VALUES ('"
				      + s->name + "|" + ival + "','SUBCAT','" + text + "'," + ival + ")");
		// ival in KEYWORD aufführen, um Eindeutigkeit zu erreichen
		pISTOOLDOC->mysubcatalogs.GetNext(p);
	}

	CString  def_templ_verz;
	CString  def_templ_produ;
	CString  def_templ_detail; // e2.50

	outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + "templ_detail"+ "','DEFAULT_TEMPLATE','" + pISTOOLDOC->m_shop.def_templ_detail + "',0)");

	outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + "templ_produ"+ "','DEFAULT_TEMPLATE','" + pISTOOLDOC->m_shop.def_templ_produ + "',0)");

	outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + "templ_verz"+ "','DEFAULT_TEMPLATE','" + pISTOOLDOC->m_shop.def_templ_verz + "',0)");


	// Benutzerdefinierte Felder für Subkataloge
	pos = CItemEx::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName *pAtt = CItemEx::extra_attrib_name.GetAt(pos);
		CString text,ival;
		if (GetDataType(pAtt,ival,text)) {

			outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('"
				      + pAtt->name + "','UDF_SUBCAT','" + text + "'," + ival + ")");
		}
		CItemEx::extra_attrib_name.GetNext(pos);
	}
	outStatements.Add("INSERT INTO " + prefix + "GLOBALS (KEYWORD, CLASS, TXTVAL, INTVAL ) VALUES ('voucher_prefix','PREFIX','" + CItem::VoucherPrefix + "',0)");

	return outStatements.GetCount();
}
