// DbReplication.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "catobj.h"
#include "synonym.h"
#include "catattrib.h"
#include "util.h"
#include "shop.h"
#include "DBStatusDlg.h"
#include "DbReplication.h"
#include <direct.h>
#include "od_catsets.h"
#include "od_Bulkset.h"
#include "dbdefines.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDbReplication 


CDbReplication::CDbReplication(CIstoolDoc *doc, CString* name, int dbtype)
{
	pdoc = doc;
	pdb_name = name;
	m_status_wnd = NULL;
	m_db_vend = dbtype;
	m_icnt = 0;
	prefix = CUtil::GetTablePrefix(pdoc);
	m_bOutputAbort = FALSE;
	m_b_dra_items_notified = FALSE;
	m_b_dra_pages_notified = FALSE;
	m_pDBDefines = new CDBDefines();
}


CDbReplication::~CDbReplication() {
	if( m_status_wnd)	delete m_status_wnd;
	delete m_pDBDefines;
}


/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CDbReplication 

void CDbReplication::Display(CString p, BOOL bBold, BOOL bUnderline, BOOL bItalic, COLORREF rgbColor, BOOL bForceOutput) {
	if ((m_status_wnd->GetInfoCtrl()->GetTextLength() < 100000) || (bForceOutput))
		m_status_wnd->Display(p, bBold, bUnderline, bItalic, rgbColor);
	else 
	{
		if (!m_bOutputAbort) {
			m_status_wnd->Display("*******\r\nAb hier reduzierte Ausgabe: nur noch wichtige Meldungen!\r\n*******\r\n");
			m_bOutputAbort = TRUE;
		}
	}
}

void CDbReplication::OnScript() 
{
	DWORD dwStartTime = ::GetTickCount();
	count_ok = 0;
	count_err = 0;
	count_doppelt = 0;
	count_test = 0;
	m_bErrorFormLicense = FALSE;

	m_b_dra_items_notified = FALSE;
	m_b_dra_pages_notified = FALSE;

	m_bmultiins_failed = false;
	if (!m_simulate)
	Display("---------------- start ------------------\r\n\r\n");

	DeleteItems();
	DeletePages();
	DeleteSItems();
	DeleteUser();
	DeleteKip();
	DeleteFormObj();
	DeleteHaendler();
	DeleteHaendlerAufschlag();
	DeleteAufschlag();
	DeleteOrderItem();
	DeletePageEx();
	DeleteItemEx();
	DeleteSynonyme();
	DeleteAList();

	WriteLists();

	POSITION p = pdoc->mypages.GetHeadPosition();
	// find root
	pdoc->init_walkObj_pages();
	while (p) {

		CPage* pa = pdoc->mypages.GetAt(p);
		if (strcmp(pa->GetPageRef(),"-1") == 0) {

			WriteCatalog(pa);
 		}
		pdoc->mypages.GetNext(p);
	}
	WritePageEx();
	WriteItemEx();

	WriteSitem();
	WriteSitemEx();

	WriteHaendler();
	WriteAufschlag();
	
	WriteForm();
	
	WriteUser();
	WriteAddress();
	WriteKIP();

	WriteOrder();
	WriteSynonyme();

	CString data;
	data.Format("SQL stmt executed %5d ok %5d twice %5d error %5d total",count_ok,count_doppelt,count_err,count_ok + count_err);
	pdoc->m_shop.myLogLine("db-replictation",data);

	CString end;
	DWORD dwEndTime = ::GetTickCount(); 
	DWORD dwRuntime = (DWORD)((dwEndTime - dwStartTime) / 1000.);
	int nRunMins = dwRuntime / 60;
	int nRunSecs = dwRuntime - nRunMins * 60;

	if (m_status_wnd->m_cancel)
		end.Format("\r\n---------------- abbruch --------------------\r\nZusammenfassung Datenbank Replikation\r\n%5d ok\r\n%5d doppelt\r\n%5d erfolglos\r\n%5d gesamt\r\n\r\n",
			    count_ok,count_doppelt,count_err,count_ok + count_err);
	else
		end.Format("\r\n---------------- fertig (%d min %d sec) --------------------\r\nZusammenfassung Datenbank Replikation\r\n%5d ok\r\n%5d doppelt\r\n%5d erfolglos\r\n%5d gesamt\r\n\r\n",
			    nRunMins, nRunSecs, count_ok,count_doppelt,count_err,count_ok + count_err);
	//	m_info += end;
	if (!m_simulate) {
		
		Display(end, 0, 0, 0, 0, 1);

		/* Hinweise */
		CString hinweise = "";
		checkHaendler(hinweise);
		if (!hinweise.IsEmpty()) {
			Display("Weitere Hinweise:\r\n", 1, 0, 0, 0, 1);
			Display(hinweise, 0, 0, 0, 0, 1);
		}

		CUtil::ExecuteCallback("on_after_releasedatabase");
	}

	//if (m_bErrorFormLicense) CUtil::ShowInvalidLicense("LE1006");
}

void CDbReplication::DeleteItems()
{
	CDelItem *p;
	int err;
	p = CDelItem::root;
	while (p) {
		if (pdoc->m_shop.m_destin && !liveview) {
			if (p->remote) {
				err=executeSQL((CString)"DELETE FROM "+ prefix + "ITEM WHERE \
ITEMID = '"+ p->ItemId  + "' AND PGID  =" + p->PageId);
//				if (!m_simulate) p->remote = 0;
			}
		} else { 
			if (p->local) {
				err=executeSQL((CString)"DELETE FROM "+ prefix + "ITEM WHERE \
ITEMID = '"+ p->ItemId  + "' AND PGID  =" + p->PageId);
//				if (!m_simulate) p->local = 0;
			}
		}
		if (m_status_wnd->m_cancel) return;
		p= p->next;
	}
}

void CDbReplication::DeleteAList()
{
	POSITION pos = pdoc->myDelAListList.GetHeadPosition();
	while (pos) {
		CDelAList *p = pdoc->myDelAListList.GetAt(pos);
		int err;
		
		if (p) {
			if (pdoc->m_shop.m_destin && !liveview) {
				if (p->remote) {
					err=executeSQL((CString)"DELETE FROM "+ prefix + "LIST WHERE LIID = '"+ p->m_liid  + "'");
				}
			} else { 
				if (p->local) {
					err=executeSQL((CString)"DELETE FROM "+ prefix + "LIST WHERE LIID = '"+ p->m_liid  + "'");
				}
			}
		}
		if (m_status_wnd->m_cancel) return;
		
		pdoc->myDelAListList.GetNext(pos);
	}
}

//Synonyme
void CDbReplication::DeleteSynonyme()
{
	CDelSynonym *p;
	int err;
	p = CDelSynonym::root;
	while(p)
	{
		if (pdoc->m_shop.m_destin && !liveview) 
		{
			if (p->remote)
			{
				err = executeSQL((CString)"DELETE FROM "+ prefix + "SYNONYME WHERE \
				KEYWORD = '"+ p->SynKey + "'");
			}
		} else
		{
			if (p->local) {
				err = executeSQL((CString)"DELETE FROM "+ prefix + "SYNONYME WHERE \
				KEYWORD = '"+ p->SynKey + "'");
			}
		}
		if (m_status_wnd->m_cancel) return;
		p= p->next;
	}
}
//
		
void CDbReplication::DeleteItemEx()
{
	CDelItemEx *p;
	int err;
	p = CDelItemEx::root;
	while (p) {
		CString nr; nr.Format("%d",p->subcatid);
		CString sqlstr = (CString)"DELETE FROM "+ prefix + "ISCAT WHERE ITEMID\
			= '"+ p->ItemId  + "' AND PGID  =" + p->PageId + " AND SCID =" + nr;
		if (pdoc->m_shop.m_destin && !liveview) {
			if (p->remote) {
				err=executeSQL(sqlstr);
//				if (!m_simulate) p->remote = 0;
			}
		} else { 
			if (p->local) {
				err=executeSQL(sqlstr);
//				if (!m_simulate) p->local = 0;
			}
		}
		if (m_status_wnd->m_cancel) return;
		p= p->next;
	}
}

void CDbReplication::DeletePages()
{
	CDelPage *p;
	int err;
	p = CDelPage::root;
	while (p) {
		if (pdoc->m_shop.m_destin && !liveview) {
			if (p->remote) {
				err=executeSQL((CString)"DELETE FROM "+ prefix + "PAGE WHERE \
PGID = "+ p->PageId);
//				if (!m_simulate) p->remote = 0;
			}
		} else 
			if (p->local) {
				err=executeSQL((CString)"DELETE FROM "+ prefix + "PAGE WHERE \
PGID = "+ p->PageId);
//				if (!m_simulate) p->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		p= p->next;
	}
}

void CDbReplication::DeletePageEx()
{
	CDelPageEx *p;
	int err;
	p = CDelPageEx::root;
	while (p) {
		CString nr; nr.Format("%d",p->subcatid);
		CString sqlstr = (CString)"DELETE FROM "+ prefix + "PSCAT WHERE PGID\
="+ p->PageId + " AND  SCID =" + nr; 
		if (pdoc->m_shop.m_destin && !liveview) {
			if (p->remote) {
				err=executeSQL(sqlstr);
//				if (!m_simulate) p->remote = 0;
			}
		} else { 
			if (p->local) {
				err=executeSQL(sqlstr);
//				if (!m_simulate) p->local = 0;
			}
		}
		if (m_status_wnd->m_cancel) return;
		p= p->next;
	}
}


void CDbReplication::DeleteSItems()
{
	CDelSItem *p;
	int err;
	p = CDelSItem::root;
	while (p) {
		CString Str;
		Str = (CString)"DELETE FROM "+ prefix + "SITM WHERE ITEMID = '"+ p->SItemId  + "'";
		if (pdoc->m_shop.m_destin && !liveview) { 
			if (p->remote) {
				err=executeSQL(Str);
//				if (!m_simulate) p->remote = 0;
			}
		} else 
			if (p->local) {
				err=executeSQL(Str);
//				if (!m_simulate) p->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		p= p->next;
	}
}

void CDbReplication::DeleteSItemsEx()
{
	CDelSItemEx *p;
	int err;
	p = CDelSItemEx::root;
	while (p) {
		CString Str;
		CString nr;
		Str = (CString)"DELETE FROM "+ prefix + "SITSCAT WHERE ITEMID = '"+ p->SItemId + "'";
		if (pdoc->m_shop.m_destin && !liveview) { 
			if (p->remote) {
				err=executeSQL(Str);
//				if (!m_simulate) p->remote = 0;
			}
		} else 
			if (p->local) {
				err=executeSQL(Str);
//				if (!m_simulate) p->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		p= p->next;
	}
}

void CDbReplication::DeleteUser()
{ 
	CDelUser *du;
	int err = 0;
	du = CDelUser::root;
	while (du) {
		CString Str;
		Str = (CString)"DELETE FROM "+ prefix + "USR WHERE KUNDENNR = '"+ du->UserId  + "'";
		if (pdoc->m_shop.m_destin && !liveview) { 
			if (du->remote) {
				err=executeSQL(Str);
//				if (!m_simulate) du->remote = 0;
			}
		} else 
			if (du->local) {
				err=executeSQL(Str);
//				if (!m_simulate) du->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		du= du->next;
	}
}

void CDbReplication::DeleteKip()
{ 
	CDelKip *ko;
	int err = 0;
	ko = CDelKip::root;
	while (ko) {
		CString Str;
		Str = (CString)"DELETE FROM "+ prefix + "KIP WHERE KUNDENNR = '" + ko->UserId  + "' AND ITEMID= '" + ko->ItemId + "'";
		if (pdoc->m_shop.m_destin && !liveview) { 
			if (ko->remote) {
				err=executeSQL(Str);
//				if (!m_simulate) du->remote = 0;
			}
		} else 
			if (ko->local) {
				err=executeSQL(Str);
//				if (!m_simulate) du->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		ko= ko->next;
	}
}

void CDbReplication::DeleteFormObj()
{ 
	CDelFormObj *dh;
	int err;
	dh = CDelFormObj::root;
	while (dh) {
		CString Str;
		Str = (CString)"DELETE FROM "+ prefix + "UDFORM WHERE FORMID = "+ dh->FormObjId;
		if (pdoc->m_shop.m_destin && !liveview) { 
			if (dh->remote) {
				err=executeSQL(Str);
//				if (!m_simulate) dh->remote = 0;
			}
		} else 
			if (dh->local) {
				err=executeSQL(Str);
//				if (!m_simulate) dh->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		dh= dh->next;
	}
}

void CDbReplication::DeleteHaendler()
{ 
	CDelHaendler *dh;
	int err;
	dh = CDelHaendler::root;
	while (dh) {
		CString Str;
		Str = (CString)"DELETE FROM "+ prefix + "MERCH WHERE ID = '"+ dh->HaendlerId  + "'";
		if (pdoc->m_shop.m_destin && !liveview) { 
			if (dh->remote) {
				err=executeSQL(Str);
//				if (!m_simulate) dh->remote = 0;
			}
		} else 
			if (dh->local) {
				err=executeSQL(Str);
//				if (!m_simulate) dh->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		dh= dh->next;
	}
}

void CDbReplication::DeleteAufschlag()
{ 
	CDelAufschlag *dh;
	int err;
	dh = CDelAufschlag::root;
	while (dh) {
		CString Str;
		Str = (CString)"DELETE FROM "+ prefix + "PAYADD WHERE PAYID = "+ dh->AufschlagId;
		if (pdoc->m_shop.m_destin && !liveview) { 
			if (dh->remote) {
				err=executeSQL(Str);
//				if (!m_simulate) dh->remote = 0;
			}
		} else 
			if (dh->local) {
				err=executeSQL(Str);
//				if (!m_simulate) dh->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		dh= dh->next;
	}
}

void CDbReplication::DeleteHaendlerAufschlag()
{ 
	CDelHaendlerAufschlag *dh;
	int err;
	dh = CDelHaendlerAufschlag::root;
	while (dh) {
		CString Str;
		Str = (CString)"DELETE FROM "+ prefix + "MERPAY WHERE PID =  "
			+ dh->AufschlagId  + " AND MID  ='" + dh->HaendlerId + "'";
 		if (pdoc->m_shop.m_destin && !liveview) { 
			if (dh->remote) {
				err=executeSQL(Str);
//				if (!m_simulate) dh->remote = 0;
			}
		} else 
			if (dh->local) {
				err=executeSQL(Str);
//				if (!m_simulate) dh->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		dh= dh->next;
	}
}

void CDbReplication::DeleteOrderItem()
{ 
	CDelOrderItem *doi;
	int err;
	doi = CDelOrderItem::root;
	while (doi) {
		CString Str,Str2;
		CString t; t.Format("%d",doi->otime);
		CString ordernr; ordernr.Format("%d", doi->ordernr);
		Str = (CString)"DELETE FROM "+ prefix + "ORDERS WHERE ORDERNR="
			+ ordernr;//  + "' AND OTIME  =" + t;
		Str2 = (CString)"DELETE FROM "+ prefix + "OITEMS WHERE ORDERNR="
			+ ordernr;//  + "' AND OTIME  =" + t;
 		if (pdoc->m_shop.m_destin && !liveview) { 
			if (doi->remote) {
				err=executeSQL(Str);
				err=executeSQL(Str2);
//				if (!m_simulate) dh->remote = 0;
			}
		} else 
			if (doi->local) {
				err=executeSQL(Str);
				err=executeSQL(Str2);
//				if (!m_simulate) dh->local = 0;
			}
		if (m_status_wnd->m_cancel) return;
		doi= doi->next;
	}
}

BOOL CDbReplication::isModified(CCatObj* p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->isModified(pdoc->m_shop.LastSaved)) return true;
	} else { 
		if (p->isModified(pdoc->m_shop.LastSavedLoc)) return true;
	}
	return false;
}

BOOL CDbReplication::isModifiedOrder(COrderItem *p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->Modified > pdoc->m_shop.LastSaved) return true;
	} else { 
		if (p->Modified > pdoc->m_shop.LastSavedLoc) return true;
	}
	return false;
}

BOOL CDbReplication::isModifiedOrder(COrderList *p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->Modified > pdoc->m_shop.LastSaved) return true;
	} else { 
		if (p->Modified > pdoc->m_shop.LastSavedLoc) return true;
	}
	return false;
}
BOOL CDbReplication::isModifiedPageEx(CPageEx *p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->Modified > pdoc->m_shop.LastSaved) return true;
	} else { 
		if (p->Modified > pdoc->m_shop.LastSavedLoc) return true;
	}
	return false;
}

BOOL CDbReplication::isModifiedItemEx(CItemEx *p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->Modified > pdoc->m_shop.LastSaved) return true;
	} else { 
		if (p->Modified > pdoc->m_shop.LastSavedLoc) return true;
	}
	return false;
}

BOOL CDbReplication::isModifiedHaendler(CHaendlerData* p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->isModified(pdoc->m_shop.LastSaved)) return true;
	} else { 
		if (p->isModified(pdoc->m_shop.LastSavedLoc)) return true;
	}
	return false;
}

BOOL CDbReplication::isModifiedAufschlag(CAufschlag* p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->isModified(pdoc->m_shop.LastSaved)) return true;
	} else { 
		if (p->isModified(pdoc->m_shop.LastSavedLoc)) return true;
	}
	return false;
}

BOOL CDbReplication::isModifiedForm(CFormObj* p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->isModified(pdoc->m_shop.LastSaved)) return true;
	} else { 
		if (p->isModified(pdoc->m_shop.LastSavedLoc)) return true;
	}
	return false;
}

BOOL CDbReplication::isModifiedHaendlerAufschlag(CHaendlerAufschlag* p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->isModified(pdoc->m_shop.LastSaved)) return true;
	} else { 
		if (p->isModified(pdoc->m_shop.LastSavedLoc)) return true;
	}
	return false;
}
BOOL CDbReplication::isModified(CSubItemEx* p) {
	if (pdoc->m_shop.m_destin && !liveview) {// Internet
		if (p->Modified > pdoc->m_shop.LastSaved) return true;
	} else { 
		if (p->Modified > pdoc->m_shop.LastSavedLoc) return true;
	}
	return false;
}

BOOL CDbReplication::isModifiedSynonym(CSynonym *p) 
{
	if (pdoc->m_shop.m_destin && !liveview) //Internet
	{
		if (p->isModified(pdoc->m_shop.LastSaved)) return true;
	}else {
		if (p->isModified(pdoc->m_shop.LastSavedLoc)) return true;
	}
	return false;
}

BOOL CDbReplication::IsFeedbackForm(CPage* p) {
	POSITION pos;
	CFormObj* form;
	pos = pdoc->myforms.GetHeadPosition();
	if (p->GetIdNr() == "0") return false;
	while (pos != NULL) {
		form = pdoc->myforms.GetAt(pos);
		if (CString(form->GetPageRef()) == CString(p->GetIdNr())) {
			if (form->GetUdc() == "udc_feedback") return TRUE;
			else return false;
		}
		pdoc->myforms.GetNext(pos);
	}
	return false;
}

void CDbReplication::WriteCatalog(CPage *pp, int sid)
{
	CString buf;
	CString r,t,e1,e2,e3,e4;
	CString s;
	int err;
	BOOL bOK = TRUE;

//	TRACE("WriteCat:\t%s\t%s\t%d\n", pp->GetIdNr(), pp->GetTemplate(), bOK);

	if (pdoc->m_shop.dra_pages) {
		if ((pp->GetIntIdNr() >= 10) &&
			(pp->GetIntIdNr() < START_INFO_PAGE)) {
			if (!m_b_dra_pages_notified) {
				Display("Datenreplizierung für Seiten ist deaktiviert.\r\n\r\n");
				m_b_dra_pages_notified = TRUE;
			}
			return;
		}
	}

	if ((pp->GetIntIdNr() >= START_FORM_PAGE) &&
		(pp->GetIntIdNr() <= END_FORM_PAGE) &&
		!CUtil::LicenseGetOptionb(pdoc->m_shop.WebServer, pdoc->m_shop.LicenseKey)) {
		// Seiten der SP-Forms nur mit gültiger Lizenz übertragen
		if (!IsFeedbackForm(pp)) { // Feedbackformulare dürfen geschrieben werden!
			CString msg;
			msg.Format("SP-Forms nicht registriert! Seite %s (%s) wird nicht angelegt.\r\n", 
				pp->GetIdNr(), pp->GetTitleText());
			if (!m_simulate) {
				Display(msg, 1, 0, 0, RGB(255,0,0), 1);
				m_bErrorFormLicense = TRUE;
			}
			bOK = FALSE;
		}
	}
	
#ifdef _DEBUG    
	if ((pp->GetIntIdNr() >= START_FORM_PAGE) &&
		(pp->GetIntIdNr() <= END_FORM_PAGE)) {
			TRACE("WriteCat:\t%s\t%s\t%d\n", pp->GetIdNr(), pp->GetTemplate(), bOK);
	}
#endif
	if (!bOK) return;

	if (isModified(pp)) {


		// bei Sonderseiten ist die Bescreibung nicht relevant und evtl. zu lang
		int pg = atoi(pp->GetIdNr());
		if  ((pg >= CPage::DPT_LOGINOK)  && (pg <= CPage::DPT_BESTELLLISTE)) r ="";
		else CUtil::HTMLConvDB(pp->GetDescription(),r);

		CUtil::HTMLConvDB(pp->GetTitel(),t);
		s.Format("%d",sid);

		CString strCreated = "";
		CString strModified = "";
		strCreated.Format("%d", (time_t)pp->Created.GetTime());
		strModified.Format("%d", (time_t)pp->Modified.GetTime());


		CString benutzerfelder;
		{
			if (pp) { // Namensliste aus erstem CPage
				POSITION d = pp->extra_attrib_data.GetHeadPosition();
				while (d) {
					CCatAttribData *ad = pp->extra_attrib_data.GetAt(d);
					benutzerfelder += ", " + ad->np->name;
					pp->extra_attrib_data.GetNext(d);
				}
			}
		}


		CString benutzerdaten;
		POSITION d = pp->extra_attrib_data.GetHeadPosition();
		while (d) {
			CCatAttribData *ad = pp->extra_attrib_data.GetAt(d);
			benutzerdaten += "," + ad->GetValueDB();
			pp->extra_attrib_data.GetNext(d);
		}


		err = 0;
		err=executeSQL((CString)"INSERT INTO "+ prefix + "PAGE (SID, PGID, PPGID,DESCR,TEMPL,IMG,TITLE,ICON,XCREATED,XMODIFIED,SEOURL" +
			benutzerfelder + ") VALUES ("
					 +  s + ","
					 +  pp->GetIdNr() + ","
					 +  pp->GetPageRef() + ",'"
					 +  r + "','"
					 +  CUtil::HTMLConvDB(pp->GetTemplate()) + "','"
					 +  CUtil::HTMLConvDB(pp->GetPicture()) + "','"
  					 +  t + "','"
					 +  CUtil::HTMLConvDB(pp->GetIcon()) + "',"+
					 +  strCreated + ","
					 +  strModified + ",'"
					 +  pp->GetSeoUrl() + "'"  + benutzerdaten + ")" );

		if (err) { // Seite schon vorhanden, versuche UPDATE

			CString benutzerdaten;
			POSITION d = pp->extra_attrib_data.GetHeadPosition();
			while (d) {
				CCatAttribData *ad = pp->extra_attrib_data.GetAt(d);
				benutzerdaten += "," + ad->np->name + " = " + ad->GetValueDB();
				pp->extra_attrib_data.GetNext(d);
			}

			err= executeSQL((CString)"UPDATE "+ prefix + "PAGE SET SID= '"    + s + "',"    +
					"PGID= '"   + pp->GetIdNr() + "',"    +
					"PPGID= '"  + pp->GetPageRef() + "'," +
					"DESCR= '"  + r + "'," +
					"TEMPL= '"  + CUtil::HTMLConvDB(pp->GetTemplate())+ "'," +
					"IMG= '"    + CUtil::HTMLConvDB(pp->GetPicture()) + "'," +
					"TITLE='"   + t + "'," +
					"ICON='"    + CUtil::HTMLConvDB(pp->GetIcon()) + "'," +
					
					"XCREATED="  + strCreated + "," +
					"XMODIFIED=" + strModified + "," +
					"SEOURL='" +  pp->GetSeoUrl() + "'" +
					benutzerdaten +
					" WHERE PGID = " + pp->GetIdNr());
		}
		if (m_status_wnd->m_cancel) return;
	}		

	if (pdoc->m_shop.dra_items) {
		if (!m_b_dra_items_notified) {
			Display("Datenreplizierung für Artikel ist deaktiviert.\r\n\r\n");
			m_b_dra_items_notified = TRUE;
		}
	} else {
		CString benutzerfelder;
		{
			CItem* it = pp->GetItem();
			if (it) { // Namensliste aus erstem Item
				POSITION d = LINK(it)->extra_attrib_data.GetHeadPosition();
				while (d) {
					CCatAttribData *ad = LINK(it)->extra_attrib_data.GetAt(d);
					benutzerfelder += ", " + ad->np->name;
					LINK(it)->extra_attrib_data.GetNext(d);
				}
			}
		}
		
		// items zu dieser Seite finden
		CItem* it = pp->GetItem();

		CString stmt;
		if (m_db_vend == CShop::MySQL)
			stmt = "REPLACE INTO "+ prefix + "ITEM (SID,PGID,ITEMID,DESCR,PRICE,IMG,\
ZTEXT,UST,ERG1,ERG2,LIST1,LIST2,TEMPL,DIMG,DETAIL,\
ERG3,ERG4,STAFM1,STAFP1,STAFM2,STAFP2,STAFM3,STAFP3,STAFM4,STAFP4,XISLINK,XCREATED,XMODIFIED,SEOURL" + benutzerfelder +") VALUES ";
		else
			stmt = "INSERT INTO "+ prefix + "ITEM (SID,PGID,ITEMID,DESCR,PRICE,IMG,\
ZTEXT,UST,ERG1,ERG2,LIST1,LIST2,TEMPL,DIMG,DETAIL,\
ERG3,ERG4,STAFM1,STAFP1,STAFM2,STAFP2,STAFM3,STAFP3,STAFM4,STAFP4,XISLINK,XCREATED,XMODIFIED,SEOURL" + benutzerfelder + ") VALUES ";
		while (it) { // items schreiben
			CString r,detailpos,e1,e2,e3,e4,z;
			++sid;
			it->notstored = FALSE;	
			if (isModified(it) || pp->is_dirty_by_import) {// falls dirty alles schreiben

				CUtil::HTMLConvDB(it->GetDescription(),r);
				
				// Zusatztext
				CUtil::HTMLConvDB(it->GetZText(),z);

				// Ergaenzung
				CUtil::HTMLConvDB(it->GetErgaenz1(),e1);

				CUtil::HTMLConvDB(it->GetErgaenz2(),e2);

				CUtil::HTMLConvDB(it->GetErgaenz3(),e3);

				CUtil::HTMLConvDB(it->GetErgaenz4(),e4);

				CString ss;		ss.Format("%d",it->GetSteuersatz());

		//		detailpos = WriteDetail(it,df); // Detail ins separates File 

				CString dtext;
				CUtil::HTMLConvDB(it->GetDetailText(),dtext);

				CString strCreated = "";
				CString strModified = "";
				strCreated.Format("%d", (time_t)it->Created.GetTime());
				strModified.Format("%d", (time_t)it->Modified.GetTime());
				
				s.Format("%d",sid);
				CString values = (CString) "(" 
						+  s  + ","
						+ it->GetPageRef() + ",'" + 
						+ it->GetIdNr() + "','"
						+ r + "','"
						+ CUtil::HTMLConvDB(it->GetPrice()) + "','"
						+ CUtil::HTMLConvDB(it->GetPicture()) + "','"
						+ z  + "','"
						+ ss + "','"
						+ e1 + "','"
						+ e2 + "','"
						+ CUtil::HTMLConvDB(it->GetListbox1()) + "','"
						+ CUtil::HTMLConvDB(it->GetListbox2()) + "','"
						+ CUtil::HTMLConvDB(it->GetTemplate()) + "','"
						+ CUtil::HTMLConvDB(it->GetDetailPicture()) + "','"
  						+ dtext +  "','"
						+ e3 + "','" 
						+ e4 + "','"
						+ CUtil::HTMLConvDB(it->getStafm1()) + "','" 
						+ CUtil::HTMLConvDB(it->getStafp1()) + "','"
						+ CUtil::HTMLConvDB(it->getStafm2()) + "','"
						+ CUtil::HTMLConvDB(it->getStafp2()) + "','"
						+ CUtil::HTMLConvDB(it->getStafm3()) + "','"
						+ CUtil::HTMLConvDB(it->getStafp3()) + "','"
						+ CUtil::HTMLConvDB(it->getStafm4()) + "','"
						+ CUtil::HTMLConvDB(it->getStafp4()) + "'";
							if (it->linkobj) // XISLINK setzen
								values += ",1";
							else 
								values += ",0";

							values += "," + strCreated;
							values += "," + strModified;
							values += ",'" + it->GetSeoUrl()+ "'";

							CString benutzerdaten;

							POSITION d = LINK(it)->extra_attrib_data.GetHeadPosition();
							while (d) {
								CCatAttribData *ad = LINK(it)->extra_attrib_data.GetAt(d);
								benutzerdaten += "," + ad->GetValueDB();
								LINK(it)->extra_attrib_data.GetNext(d);
							}
							values += benutzerdaten + ")";

							CString UpdStr = (CString)"UPDATE "+ prefix + "ITEM SET SID= '"    + s + "'," +
										"PGID= '"   + it->GetPageRef() + "'," +
										"ITEMID= '" + it->GetIdNr() + "'," +
										"DESCR= '"  + r + "'," +
										"PRICE= '"  + CUtil::HTMLConvDB(it->GetPrice())+ "'," +
										"IMG= '"    + CUtil::HTMLConvDB(it->GetPicture()) + "'," +
										"ZTEXT= '"  + z  + "'," +
										"UST= '"    + ss + "'," +
										"ERG1= '"   + e1 + "'," +
										"ERG2= '"   + e2 + "'," +
										"LIST1= '"  + CUtil::HTMLConvDB(it->GetListbox1()) +"'," +
										"LIST2= '"  + CUtil::HTMLConvDB(it->GetListbox2()) + "'," +
										"TEMPL= '"  + CUtil::HTMLConvDB(it->GetTemplate()) + "'," +
										"DIMG= '"   + CUtil::HTMLConvDB(it->GetDetailPicture()) + "'," +
										"DETAIL= '" + dtext + "'," +
										"ERG3= '"   + e3 + "'," +
										"ERG4= '"   + e4 + "'," +
										"STAFM1= '" + CUtil::HTMLConvDB(it->getStafm1()) +"'," +
										"STAFP1= '" + CUtil::HTMLConvDB(it->getStafp1()) +"'," +
										"STAFM2= '" + CUtil::HTMLConvDB(it->getStafm2()) +"'," +
										"STAFP2= '" + CUtil::HTMLConvDB(it->getStafp2()) +"'," +
										"STAFM3= '" + CUtil::HTMLConvDB(it->getStafm3()) +"'," +
										"STAFP3= '" + CUtil::HTMLConvDB(it->getStafp3()) +"'," +
										"STAFM4= '" + CUtil::HTMLConvDB(it->getStafm4()) +"'," +
										"STAFP4= '" + CUtil::HTMLConvDB(it->getStafp4()) +"'";
										if (it->linkobj)
											UpdStr += ",XISLINK=1";
										else 
											UpdStr += ",XISLINK=0";

										UpdStr += ",XCREATED=" + strCreated;
										UpdStr += ",XMODIFIED=" + strModified;
										UpdStr += ",SEOURL='" + it->GetSeoUrl() + "'";


							CString benutzerupdstr;
							POSITION u = LINK(it)->extra_attrib_data.GetHeadPosition();
							while (u) {
								CCatAttribData *ad = LINK(it)->extra_attrib_data.GetAt(u);
								benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB();
								LINK(it)->extra_attrib_data.GetNext(u);
							}
							UpdStr += benutzerupdstr + " WHERE ITEMID = '" + it->GetIdNr() +
								"' AND PGID =" + it->GetPageRef(); 
					MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
			}

			it = it->GetNext();
			if (m_status_wnd->m_cancel) return;

		}
		pp->is_dirty_by_import = false;
		MultiInsert(0,stmt,"",""); // Buffer leeren
		//Seiten und Artikel schreiben	
	}

	CPage *cp = NULL;
	int start = 0;
    // alle Unterseiten
	cp = (CPage*) pdoc->ppagemap->Find(pp->GetIdNr(),start);
	while( cp ) {
		++sid;
		WriteCatalog(cp,sid);
		cp = (CPage*) pdoc->ppagemap->Find(pp->GetIdNr(),start);
		if (m_status_wnd->m_cancel) return;
	}
}

void CDbReplication::WriteLists()
{
	if (pISTOOLDOC->m_shop.dra_lists) {
		Display("Datenreplizierung für Listen ist deaktiviert.\r\n\r\n");
		return;
	}

	CString buf,tmp;
	int err;
	//Listen schreiben
    POSITION l = pdoc->myalists.GetHeadPosition();
	while (l) { 
		CAList* pl = pdoc->myalists.GetAt(l);
		if (isModified(pl)) {

			CUtil::HTMLConvDB(pl->GetDescription(),tmp);

			err = executeSQL((CString)"INSERT INTO "+ prefix + "LIST (LIID,DESCR) VALUES ('" 
			+ CUtil::HTMLConvDB(pl->GetIdNr()) + "','"
			+ tmp + "')");

			if (err) {
				executeSQL((CString)"UPDATE "+ prefix + "LIST SET \
LIID ='" + CUtil::HTMLConvDB(pl->GetIdNr()) + "', \
DESCR ='" + tmp + "' WHERE LIID = '" + CUtil::HTMLConvDB(pl->GetIdNr()) + "'");
			}
		}
		if (m_status_wnd->m_cancel) return;
		pdoc->myalists.GetNext(l);
	}
}

//Synonyme
void CDbReplication::WriteSynonyme()
{
	int err;
	POSITION pos = pdoc->m_shop.m_SynonymList.GetHeadPosition();
	while(pos)
	{
		CSynonym* syn = (CSynonym*)pdoc->m_shop.m_SynonymList.GetAt(pos);
		
		if(isModifiedSynonym(syn))
		{
			err = executeSQL((CString)"INSERT INTO "+ prefix 
			+ "SYNONYME (KEYWORD,SYNONYM) VALUES ('" + syn->GetSynKey() + "','" + syn->GetSynonym() + "')");
		
			if (err)
			{
					executeSQL((CString)"UPDATE "+ prefix + "SYNONYME SET SYNONYM ='" 
				+ syn->GetSynonym() + "' WHERE KEYWORD ='" + syn->GetSynKey() + "'");
			}
		}
		if (m_status_wnd->m_cancel) return;
		
		pdoc->m_shop.m_SynonymList.GetNext(pos);
		
	}
}
//

void CDbReplication::WriteSitem()
{
	if (pISTOOLDOC->m_shop.dra_items) {
		if (!m_b_dra_items_notified) {
			Display("Datenreplizierung für Artikel ist deaktiviert.\r\n\r\n");
			m_b_dra_items_notified = TRUE;
		}
		return;
	}

	CString buf,tmp;
//	int err;
	int sid = 0;
	CString stmt;


	CString benutzerfelder;

	{   //namensliste aus erstem Element zusammenstellen
		POSITION p = pdoc->myitems.GetHeadPosition();
		while(p) {
			CItem* it = pdoc->myitems.GetAt(p);
			if (!it->GetLink()) { 
				CSubItem *si = it->GetSubItem();
				if (si) { 
					POSITION u = CItem::extra_attrib_name.GetHeadPosition();
					while (u) {
						CCatAttribName *an = CItem::extra_attrib_name.GetAt(u);
						if((an->use_in_subitems) && (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
								benutzerfelder += ", " + an->name;
						}
						CItem::extra_attrib_name.GetNext(u);
					}
					break; // ein Element gefunden
				}
			}
			pdoc->myitems.GetNext(p);
		}
	}

	if (m_db_vend == CShop::MySQL)
		stmt = "REPLACE INTO "+ prefix + "SITM (SID, ITEMID, MITEMID , PRICE, DESCR, XCREATED, XMODIFIED " + benutzerfelder + ") VALUES ";
	else
		stmt = "INSERT INTO "+ prefix + "SITM (SID, ITEMID, MITEMID , PRICE, DESCR, XCREATED, XMODIFIED " + benutzerfelder + ") VALUES ";
	//Variantenartikel
	POSITION p = pdoc->myitems.GetHeadPosition();
	while(p) {
		CItem* it = pdoc->myitems.GetAt(p);
		if (!it->GetLink()) { 
			int nInitialSID = sid;				// Zwischenspeichern der Sortierung, bei Änderungen wird sid wieder auf diesen Wert gesetzt
			BOOL bUpdateVariants = FALSE;		// Mindestens eine Variante ist geändert worden
			CSubItem *si = it->GetSubItem();

			// Bestimmen, ob eine Variante geändert wurde
			while (si) {
				sid++;
				if (isModified(si)) {
					bUpdateVariants = TRUE;
					sid = nInitialSID; // Damit die Sortierung unten nochmal neu gestartet wird
					break;
				}
				si = si->GetNext();
			}
			
			// Es wurd mindestens eine Variante geändert, in diesem Fall müssen alle Varianten des Artikels neu geschrieben werden.
			// Andernfalls kommt die Sortierung durcheinander falls nur einzelne Varianten geändert / hinzugefügt wurden.

			// Ursache des Problems ist die Art der Vergabe der Sortierreihenfolge.
			// Wenn zb Varianten importiert werden, werden die im Workcenter vorne eingefügt.
			// Beim Update wird jede neue Variante in die DB geschrieben und sid erhöht.
			// Dabei kann es dann auftreten, dass sids mehrfach benutzt werden, da die nachfolgenden Varianten NICHT aktualisiert werden.
			// Die neu importierten Artikel tauchen dann letztlich zwischen den bestehenden Varianten auf.

			if (bUpdateVariants) {
				si = it->GetSubItem();
				while (si) { 
					++sid;
					//if (isModified(si)) {
						CString r,s;
						s.Format("%d",sid);
						CUtil::HTMLConvDB(si->GetDescription(),tmp);

						CString strCreated = "";
						CString strModified = "";
						strCreated.Format("%d", (time_t)si->Created.GetTime());
						strModified.Format("%d", (time_t)si->Modified.GetTime());

						CString values = "(" + s + ",'" +
							si->GetIdNr() + "','" +
							si->GetItemRef() + "','" +
							CUtil::HTMLConvDB(si->GetPrice()) + "','" +
							tmp + "'";
							values += "," + strCreated;
							values += "," + strModified;

							CString benutzerdaten;
							
							POSITION u = CItem::extra_attrib_name.GetHeadPosition();
							while (u) {
								CCatAttribName *an = CItem::extra_attrib_name.GetAt(u);
								if(an->use_in_subitems && (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
									POSITION d = si->extra_attrib_data.GetHeadPosition();
									while (d) {
										CCatAttribData *ad = si->extra_attrib_data.GetAt(d);
										if (ad->np == an) { 
											benutzerdaten += "," + ad->GetValueDB();
										}
										si->extra_attrib_data.GetNext(d);
									}
									benutzerfelder += ", " + an->name;
								}
								CItem::extra_attrib_name.GetNext(u);
							}
							values += benutzerdaten + ")";
				
						
						CString UpdStr = (CString) "UPDATE "+ prefix + "SITM SET "
						+ "SID ="      +  s + "," 
						+ "ITEMID  ='" +  si->GetIdNr() + "',"
						+ "MITEMID ='" +  si->GetItemRef() + "',"
						+ "PRICE   ='" +  CUtil::HTMLConvDB(si->GetPrice()) + "',"
						+ "DESCR   ='" +  tmp + (CString) "'";
						UpdStr += ",XCREATED=" + strCreated;
						UpdStr += ",XMODIFIED=" + strModified;

						CString benutzerupdstr;
						u = CItem::extra_attrib_name.GetHeadPosition();
						while (u) {
							CCatAttribName *an = CItem::extra_attrib_name.GetAt(u);
							if(an->use_in_subitems && (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX)) {
								POSITION d = si->extra_attrib_data.GetHeadPosition();
								while (d) {
									CCatAttribData *ad = si->extra_attrib_data.GetAt(d);
									if (ad->np == an) { 
										benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB();
									}		
									si->extra_attrib_data.GetNext(d);
								}
							}
							CItem::extra_attrib_name.GetNext(u);
						}
						UpdStr += benutzerupdstr + " WHERE ITEMID = '" + si->GetIdNr() + "'"; 

						MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
					//}			
					if (m_status_wnd->m_cancel) return;
					si = si->GetNext();
				}
			}
		}
		if (m_status_wnd->m_cancel) return;
		pdoc->myitems.GetNext(p);
	}
	MultiInsert(0,stmt,"",""); // Buffer leeren
}

void CDbReplication::WriteSitemEx()
{
	if (pISTOOLDOC->m_shop.dra_items) {
		if (!m_b_dra_items_notified) {
			Display("Datenreplizierung für Artikel ist deaktiviert.\r\n\r\n");
			m_b_dra_items_notified = TRUE;
		}
		return;
	}

	CString buf,tmp;
//	int err;
	CString stmt;
	if (m_db_vend == CShop::MySQL)
		stmt = "REPLACE INTO "+ prefix + "SITSCAT (SID, SCID, ITEMID, PRICE, DESCR) VALUES ";
	else
		stmt = "INSERT INTO "+ prefix + "SITSCAT (SID, SCID, ITEMID, PRICE, DESCR) VALUES ";

	int sid = 0;
 	//Variantenartikel im Subkatalog (keine Benutzerdefinierten Felder)
	//nur für die Modifikation des Preises gedacht
	POSITION p = pdoc->myitems.GetHeadPosition();
	while(p) {
		CItem* it = pdoc->myitems.GetAt(p);
		if (!it->GetLink()) { 
			CSubItem *si = it->GetSubItem();
			while (si) {   
				CSubItemEx *ne = si->subitemexroot;
				while (ne) {
					++sid;
					if (isModified(ne)) {
						CString sidstr;
						sidstr.Format("%d",sid);
						CString s;
						s.Format("%d",ne->subcatid);
						CString values = "(" + sidstr +","+ s + ",'" +
							si->GetIdNr() + "','" +
							CUtil::HTMLConvDB(ne->GetPrice()) + "','"+CUtil::HTMLConvDB(ne->GetDescription())+"')";

						CString UpdStr = (CString) "UPDATE "+ prefix + "SITSCAT SET "
						+ "PRICE   ='" +  CUtil::HTMLConvDB(ne->GetPrice()) + "',"
						+ "SID = " + sidstr + ",DESCR='"+CUtil::HTMLConvDB(ne->GetDescription())+"'"; 

						UpdStr += (CString)" WHERE ITEMID = '" + si->GetIdNr() + "' AND SCID =" + s;
						MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
					}			
					if (m_status_wnd->m_cancel) return;
					ne = ne->GetNext();
				}
				si = si->GetNext();
			}
		}
		if (m_status_wnd->m_cancel) return;
		pdoc->myitems.GetNext(p);
	}
	MultiInsert(0,stmt,"",""); // Buffer leeren
}

void CDbReplication::WriteItemEx()
{
	if (pISTOOLDOC->m_shop.dra_items) {
		if (!m_b_dra_items_notified) {
			Display("Datenreplizierung für Artikel ist deaktiviert.\r\n\r\n");
			m_b_dra_items_notified = TRUE;
		}
		return;
	}

	CString buf,tmp;
//	int err;
	int sid = 0;

	
	CString benutzerfelder;


	{   //namensliste aus erstem Element zusammenstellen
		if (!pdoc->myitems.IsEmpty()) {
			POSITION p = pdoc->myitems.GetHeadPosition();
			CItem* it = pdoc->myitems.GetAt(p);
			if (it->itemexroot) {
				CItemEx *ne = it->itemexroot;
				if (ne) {
					POSITION d = ne->extra_attrib_data.GetHeadPosition();
					while (d) {
						CCatAttribData *ad = ne->extra_attrib_data.GetAt(d);
						benutzerfelder += ", " + ad->np->name;
						ne->extra_attrib_data.GetNext(d);
					}
				}
			}
		}

	}
	//Artikel aus Subcataloge
	CString stmt;
	if (m_db_vend == CShop::MySQL)
		stmt = "REPLACE INTO "+ prefix + "ISCAT (ITEMID,SCID,MODI,PGID,BESTNR,PRICE,STAFM1,STAFP1,STAFM2,STAFP2,STAFM3,STAFP3,STAFM4,STAFP4" + benutzerfelder + ") VALUES ";
	else
		stmt = "INSERT INTO "+ prefix + "ISCAT (ITEMID,SCID,MODI, PGID,BESTNR,PRICE,STAFM1,STAFP1,STAFM2,STAFP2,STAFM3,STAFP3,STAFM4,STAFP4" + benutzerfelder + ") VALUES ";
	POSITION p = pdoc->myitems.GetHeadPosition();
	while(p) {
		CItem*  it = pdoc->myitems.GetAt(p);
		if ((LINK(it))->itemexroot) {
			CItemEx *itex = it->itemexroot;  // evtl. Verknüpfung
			CItemEx *ne = LINK(it)->itemexroot; //Originalartikel
			// Wenn Originalartikel geändert, auch Verknüpfung übertragen
			// Neu angelegte Verknüpfung übertragen
			while (ne) {
				if ( (isModifiedItemEx(ne) || isModifiedItemEx(itex)) && !itex->hidden) {
					CString s;
					s.Format("%d",ne->subcatid);
					CString values = (CString)"('" + it->GetIdNr() + (CString)"',"
							 + s + (CString)","
							 + (ne->modified?"1":"0") + (CString)","
							 + it->GetPageRef() + (CString)",'"
							 + CUtil::HTMLConvDB(ne->BestellNr)    + (CString)"','"
							 + CUtil::HTMLConvDB(ne->Price)     + (CString)"','"
							 + CUtil::HTMLConvDB(ne->stafm1)    + (CString)"','"
							 + CUtil::HTMLConvDB(ne->stafp1)    + (CString)"','"
							 + CUtil::HTMLConvDB(ne->stafm2)    + (CString)"','"
							 + CUtil::HTMLConvDB(ne->stafp2)    + (CString)"','"
							 + CUtil::HTMLConvDB(ne->stafm3)    + (CString)"','"
							 + CUtil::HTMLConvDB(ne->stafp3)    + (CString)"','"
							 + CUtil::HTMLConvDB(ne->stafm4)    + (CString)"','"
							 + CUtil::HTMLConvDB(ne->stafp4)    + (CString)"'";
					CString benutzerdaten;
					POSITION d = ne->extra_attrib_data.GetHeadPosition();
					while (d) {
						CCatAttribData *ad = ne->extra_attrib_data.GetAt(d);
						benutzerdaten += "," + ad->GetValueDB() + "";
						ne->extra_attrib_data.GetNext(d);
					}
					values += benutzerdaten + ")";

					
					CString UpdStr = (CString)"UPDATE "+ prefix + "ISCAT SET " +
						"ITEMID ='" + it->GetIdNr() + (CString)"'," +
						"SCID   =" + s			    + (CString)"," +
						"MODI   =" + (ne->modified?"1":"0")  + (CString)"," +
						"PGID  =" + it->GetPageRef() + (CString)"," +
						"BESTNR ='" + CUtil::HTMLConvDB(ne->BestellNr) + (CString)"'," +
						"PRICE  ='" + CUtil::HTMLConvDB(ne->Price)     + (CString)"'," +
						"STAFM1 ='" + CUtil::HTMLConvDB(ne->stafm1)    + (CString)"'," +
						"STAFP1 ='" + CUtil::HTMLConvDB(ne->stafp1)    + (CString)"'," +
						"STAFM2 ='" + CUtil::HTMLConvDB(ne->stafm2)    + (CString)"'," +
						"STAFP2 ='" + CUtil::HTMLConvDB(ne->stafp2)    + (CString)"'," +
						"STAFM3 ='" + CUtil::HTMLConvDB(ne->stafm3)    + (CString)"'," +
						"STAFP3 ='" + CUtil::HTMLConvDB(ne->stafp3)    + (CString)"'," +
						"STAFM4 ='" + CUtil::HTMLConvDB(ne->stafm4)    + (CString)"'," + 
						"STAFP4 ='" + CUtil::HTMLConvDB(ne->stafp4)    + (CString)"'"; 
						CString benutzerupdstr;
						POSITION u = ne->extra_attrib_data.GetHeadPosition();
						while (u) {
							CCatAttribData *ad = ne->extra_attrib_data.GetAt(u);
							benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB() + "";
							ne->extra_attrib_data.GetNext(u);
						}
						UpdStr += benutzerupdstr + " WHERE ITEMID = '" + it->GetIdNr() + "' AND PGID =" + it->GetPageRef() + " AND SCID = " + s;
					MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
				}

				if (m_status_wnd->m_cancel) return;
				ne    =  ne->next;
				itex  =  itex->next;
			}
		}
		if (m_status_wnd->m_cancel) return;
		pdoc->myitems.GetNext(p);

	}
	MultiInsert(0,stmt,"",""); // Buffer leeren
}	

void CDbReplication::WritePageEx()
{
	CString buf,tmp;
	int sid = 0;
	CString stmt;
	//Artikel aus Subcataloge
	POSITION p = pdoc->mypages.GetHeadPosition();
	while(p) {
		CPage* pg = pdoc->mypages.GetAt(p);
		BOOL bDoNotReplicate = FALSE;

		if (pdoc->m_shop.dra_pages) {
			if ((pg->GetIntIdNr() >= 10) &&
				(pg->GetIntIdNr() < START_INFO_PAGE)) {
				if (!m_b_dra_pages_notified) {
					Display("Datenreplizierung für Seiten ist deaktiviert.\r\n\r\n");
					m_b_dra_pages_notified = TRUE;
				}
				bDoNotReplicate = TRUE;
			}
		}

		if (pg->pageexroot && !bDoNotReplicate) {

			CString benutzerfelder;
			// Namensliste aus erstem CPageEx
			CPageEx *ne = pg->pageexroot;

			POSITION d = ne->extra_attrib_data.GetHeadPosition();
			while (d) {
				CCatAttribData *ad = ne->extra_attrib_data.GetAt(d);
				benutzerfelder += ", " + ad->np->name;
				ne->extra_attrib_data.GetNext(d);
			}

	if (m_db_vend == CShop::MySQL)
		stmt = "REPLACE INTO "+ prefix + "PSCAT (PGID,SCID,TEMPL,DESCR,TITLE " + benutzerfelder + ") VALUES ";
	else
		stmt = "INSERT INTO "+ prefix + "PSCAT (PGID,SCID,TEMPL,DESCR,TITLE " + benutzerfelder + ") VALUES ";

			while (ne) {
				if (isModifiedPageEx(ne) && !ne->Gethidden()) {
					CString benutzerdaten; // für Inserte
					{
						POSITION d = ne->extra_attrib_data.GetHeadPosition();
						while (d) {
						CCatAttribData *ad =  ne->extra_attrib_data.GetAt(d);
							benutzerdaten += "," + ad->GetValueDB();
							ne->extra_attrib_data.GetNext(d);
						} 
					}
					CString benutzerdaten_update; // für Update
					{
						POSITION d = ne->extra_attrib_data.GetHeadPosition();
						while (d) {
							CCatAttribData *ad = ne->extra_attrib_data.GetAt(d);
							benutzerdaten_update += "," + ad->np->name + " = " + ad->GetValueDB();
							ne->extra_attrib_data.GetNext(d);
						}
					}

					CString s;
					CString descr;
					CString title;
					int i = pg->GetIntIdNr();				
					if ((i == CPage::DPT_CART) ||
						(i == CPage::DPT_MESSAGE) ||
						(i == CPage::DPT_SEARCH) ||
						(i == CPage::DPT_BESTELLLISTE))
					{   // aus Perfomancegünden wird die Spalte DESCR benutzt
						descr = ne->GetTemplate2();
					} else {
						descr = ne->Description;
					}

					if (i == CPage::DPT_SEARCH) { // Suche
						title = ne->GetTemplate3();
					} else {
						title = ne->Title;
					}

					if (i == CPage::DPT_ALTER_ORDER) {
						title = ne->GetTemplate2();
						descr = ne->GetTemplate3();
					}
					// für DB quoten
					title = CUtil::HTMLConvDB(title);
					descr = CUtil::HTMLConvDB(descr);
					s.Format("%d",ne->subcatid);
					CString values = (CString) "("
 					     + pg->GetIdNr() + (CString)","
 					     + s			 + (CString)",'"
						 + CUtil::HTMLConvDB(ne->GetTemplate()) + (CString)"','"
						 + descr + (CString)"','"
						 + title + "'" + benutzerdaten  + (CString)")";




					CString UpdStr = (CString) "UPDATE "+ prefix + "PSCAT SET " +
						"TEMPL   ='" + CUtil::HTMLConvDB(ne->GetTemplate())	+ (CString)"', " + 
						"DESCR   ='" + descr + (CString)"', " + 
						"TITLE   ='" + title + (CString)"' " + benutzerdaten_update + 
						" WHERE PGID = " + pg->GetIdNr() + " AND SCID = " + s;

					MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
				}
				if (m_status_wnd->m_cancel) return;
				ne=ne->next;
			}
		}
		if (m_status_wnd->m_cancel) return;
		pdoc->mypages.GetNext(p);
	}
	MultiInsert(0,stmt,"",""); // Buffer leeren
}	

void CDbReplication::WriteHaendler()
{
	CString buf,tmp;
	int err;

	POSITION p = pdoc->myhaendlerlist.GetHeadPosition();
	while(p) {
		CHaendlerData* hl = pdoc->myhaendlerlist.GetAt(p);
		CString subcatstr ="";
		if (hl->subcatids.GetCount() == 0) {
			subcatstr = "-1";
		} else {
			// Format "s1:s3:s4" Liste der gültigen Subcats für diesen Händler
			for (int i = 0; i < hl->subcatids.GetCount(); ++i) {
				CString temp;
				temp.Format("%d:", hl->subcatids[i]);
				subcatstr += temp;
			}
			// letzten ":" entfernen
			subcatstr = subcatstr.Left(subcatstr.GetLength() -1); 
		}
		if (isModifiedHaendler(hl)) {

			CString benutzerfelder;
			POSITION b = CHaendlerData::extra_attrib_name.GetHeadPosition();
			while (b) {
				CCatAttribName *an = CHaendlerData::extra_attrib_name.GetAt(b);
				if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
					benutzerfelder += ", " + an->name;
				}
				CHaendlerData::extra_attrib_name.GetNext(b);
			}			

			CString benutzerdaten;
			POSITION d = hl->extra_attrib_data.GetHeadPosition();
			while (d) {
				CCatAttribData *ad = hl->extra_attrib_data.GetAt(d);
				benutzerdaten += "," + ad->GetValueDB() + "";
				hl->extra_attrib_data.GetNext(d);
			}

			err = executeSQL((CString)"INSERT INTO "+ prefix + "MERCH (EMAIL, EMAILREPLY, MERCH_ACK ,\
EMAIL2, MERCH_ACK2,FORMEMAIL,\
ID, CUST_ACK, LOGO, NAME , URL, ZUSTATZ, IMPRESSUM, IMPDATEI, CSUBJ, MSUBJ, STANDARD, SUBC,\
RIANZ,RSATZ,RTEXT,RAB,VKIANZ, VKBET,VKTEXT,VKBIS,\
MKIANZ,MKBET,MKTEXT,MKBIS,ZKIANZ,BDVORL,USTINAZ,NETTO,DEFUSER " + benutzerfelder + ") VALUES ('"
		 					 + CUtil::HTMLConvDBnoCR(hl->Gethemail()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethemailreply()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethhaendler_ack()) + "','"
		 					 + CUtil::HTMLConvDBnoCR(hl->Gethemail2()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethhaendler_ack2()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->hformemail) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethid()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethkunde_ack()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethlogo()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethname()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethurl_hp()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethzusatz()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethimpressum()) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->Gethimpdatei()) + "','"
							 + CUtil::ConvDB(hl->Gethcsubj()) + "','"
							 + CUtil::ConvDB(hl->Gethmsubj()) + "','"
							 + (hl->Getstandard() ? "1" : "0") + "','"
							 + subcatstr + "',"

							 + CUtil::i2s(hl->m_rabatt_immer_anz) + ",'"
							 + CUtil::f2s(hl->m_RabattSatz) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->m_RabattText) + "','"
							 + CUtil::c2s(hl->m_RabattAb) + "',"

							 + CUtil::i2s(hl->m_versandk_immer_anz) + ",'"
							 + CUtil::c2s(hl->m_VersandKBetrag) + "','"
							 + CUtil::HTMLConvDBnoCR(hl->m_VersandKText) + "','"
							 + CUtil::c2s(hl->m_VersandKBis) + "',"

							 + CUtil::i2s(hl->m_minderk_immer_anz) + ",'"
							 + CUtil::c2s(hl->m_MinderKBetrag) + "','"
							 + CUtil::HTMLConvDB(hl->m_MinderKText) + "','"
							 + CUtil::c2s(hl->m_MinderKBis) + "',"

							 + CUtil::i2s(hl->m_zahlungsk_immer_anz) + ",'"
							 + CUtil::HTMLConvDBnoCR(hl->m_bestelldaten_vorl.GetFilename()) + "',"

							 + CUtil::i2s(hl->m_ust_immer_anz) + ","
							 + CUtil::i2s(hl->m_ust_netto_preise) + ",'"
							 + hl->DefaultUser + "'" + 
							 + benutzerdaten + 
							 ")");
			if (err) {
				CString benutzerupdstr;
				POSITION p = hl->extra_attrib_data.GetHeadPosition();
				while (p) {
					CCatAttribData *ad = hl->extra_attrib_data.GetAt(p);
					benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB() + "";
					hl->extra_attrib_data.GetNext(p);
				}
							 executeSQL((CString)"UPDATE "+ prefix + "MERCH SET \
EMAIL  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethemail()) + "', \
EMAILREPLY  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethemailreply()) + "', \
MERCH_ACK  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethhaendler_ack()) + "', \
ID  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethid()) + "', \
CUST_ACK  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethkunde_ack()) + "', \
LOGO  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethlogo()) + "', \
NAME  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethname()) + "', \
URL  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethurl_hp()) + "', \
ZUSTATZ  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethzusatz()) + "', \
IMPRESSUM  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethimpressum()) + "', \
IMPDATEI  ='" +  CUtil::HTMLConvDBnoCR(hl->Gethimpdatei()) + "', \
CSUBJ  ='" +  CUtil::ConvDB(hl->Gethcsubj()) + "', \
MSUBJ  ='" +  CUtil::ConvDB(hl->Gethmsubj()) + "', \
STANDARD  ='" +  (hl->Getstandard() ? "1" : "0") + "',\
SUBC  ='" +  subcatstr + "', \
RIANZ  =" + CUtil::i2s(hl->m_rabatt_immer_anz) + ",\
RSATZ  ='" + CUtil::f2s(hl->m_RabattSatz) + "',\
RTEXT  ='" + CUtil::HTMLConvDBnoCR(hl->m_RabattText) + "',\
RAB    ='" + CUtil::c2s(hl->m_RabattAb) + "',\
VKIANZ =" + CUtil::i2s(hl->m_versandk_immer_anz) + ",\
VKBET  ='" + CUtil::c2s(hl->m_VersandKBetrag) + "',\
VKTEXT ='" + CUtil::HTMLConvDBnoCR(hl->m_VersandKText) + "',\
VKBIS  ='" + CUtil::c2s(hl->m_VersandKBis) + "',\
MKIANZ =" + CUtil::i2s(hl->m_minderk_immer_anz) + ",\
MKBET  ='" + CUtil::c2s(hl->m_MinderKBetrag) + "',\
MKTEXT ='" + CUtil::HTMLConvDBnoCR(hl->m_MinderKText) + "',\
MKBIS  ='" + CUtil::c2s(hl->m_MinderKBis) + "',\
ZKIANZ =" + CUtil::i2s(hl->m_zahlungsk_immer_anz) + ",\
BDVORL ='" + hl->m_bestelldaten_vorl.GetFilename() + "',\
USTINAZ=" + CUtil::i2s(hl->m_ust_immer_anz) + ",\
NETTO  =" + CUtil::i2s(hl->m_ust_netto_preise) + ",\
EMAIL2 ='"      + CUtil::HTMLConvDBnoCR(hl->hemail2) + "',\
MERCH_ACK2 ='"  + CUtil::HTMLConvDBnoCR(hl->hhaendler_ack2.GetFilename()) + "',\
FORMEMAIL  ='"  + CUtil::HTMLConvDBnoCR(hl->hformemail) + "', \
DEFUSER    ='"  + hl->DefaultUser + "' " + 
benutzerupdstr +
" WHERE ID ='"  + hl->Gethid() + "'");

						}
		}
		if (m_status_wnd->m_cancel) return;

		WriteHaendlerAufschlag(hl);

		pdoc->myhaendlerlist.GetNext(p);
	}
}


void CDbReplication::WriteForm()
{
	CString buf,tmp;
	int err;
	POSITION p = pdoc->myforms.GetHeadPosition();
	while(p) {
		CFormObj* pf = pdoc->myforms.GetAt(p);
		if (isModifiedForm(pf)) {
			BOOL bOK = TRUE;
			if (!CUtil::LicenseGetOptionb(pdoc->m_shop.WebServer, pdoc->m_shop.LicenseKey)) {
				// SP-Forms nur mit gültiger Lizenz übertragen
				if (pf->GetUdc() != "udc_feedback") { // Feedbackformulare dürfen geschrieben werden!
					CString msg = "SP-Forms nicht registriert! Formulare werden nicht angelegt.\r\n";
					if (!m_simulate) {
						Display(msg, 1, 0, 0, RGB(255,0,0), 1);
						m_bErrorFormLicense = TRUE;
					}
					bOK = FALSE;
				}
			}
#ifdef _DEBUG
			TRACE("WriteForm:\t%s\t%s\t%d\n", pf->GetPageRef(), pf->GetUdc(), bOK);
#endif
			if (bOK) {
				err = executeSQL((CString)"INSERT INTO " + prefix + "UDFORM (FORMID,PGID,\
				TYPE,UDC,MAIL_SUBJ,MERCH_MTEMPL,CUST_MTEMPL,NEXTPGID,ATYPE,ATEMPL,CAPTCHA) VALUES ("
		 						+ pf->GetIdNr() + ","
		 						+ pf->GetPageRef() + ","
								+ CUtil::i2s(pf->GetRType()) + ",'"
								+ pf->GetUdc() + "'  ,'"
								+ CUtil::ConvDB(pf->GetMailSubject()) + "','"
								+ pf->GetMerchMailTemplate() + "','"
								+ pf->GetUsrMailTemplate() + "',"
								+ pf->GetNextPage() + ","
								+ CUtil::i2s(pf->GetActionTypeNr()) + ",'"
								+ pf->GetActionTemplate() + "'," +
								+ (pf->getUseCaptcha() ? "1" : "0") +
								")");
				if (err) {
					executeSQL((CString)"UPDATE "+ prefix + "UDFORM SET \
FORMID=" + pf->GetIdNr() + ",\
PGID  =" + pf->GetPageRef()  + ",\
TYPE  =" + CUtil::i2s(pf->GetRType()) + ",\
UDC   ='" + pf->GetUdc()  + "',\
MAIL_SUBJ ='" +  CUtil::ConvDB(pf->GetMailSubject()) + "',\
MERCH_MTEMPL ='" +  pf->GetMerchMailTemplate() + "',\
CUST_MTEMPL	='" + pf->GetUsrMailTemplate() + "',\
NEXTPGID =" + pf->GetNextPage() + ",\
ATYPE =" + CUtil::i2s(pf->GetActionTypeNr()) +  ",\
ATEMPL ='" + pf->GetActionTemplate() +  "',\
CAPTCHA = " + (pf->getUseCaptcha() ? "1" : "0") + " \
WHERE FORMID = " + pf->GetIdNr());
						}
			}
		}
		if (m_status_wnd->m_cancel) return;
		pdoc->myforms.GetNext(p);
	}
}

void CDbReplication::WriteAufschlag()
{
	CString buf,tmp;
	int err;
	int count = 0;
	POSITION p = pdoc->myaufschlaglist.GetHeadPosition();
 	while(p) {
		CAufschlag* al = pdoc->myaufschlaglist.GetAt(p);
		if (isModifiedAufschlag(al)) {
			CString AufId; AufId.Format("%d",al->AufschlagId);
			CString ZsCd; ZsCd.Format("%d",al->zscode);
			CString SortId; SortId.Format("%d",count);
			CString lang; lang.Format("%d", al->language);
			err = executeSQL((CString)"INSERT INTO "+ prefix + "PAYADD (PAYID ,SID ,\
ZSCODE,NAME,FORM,CUSTACK,PRICE,PRICELIMIT,PRICEAD,LANG) VALUES ("
							 + AufId + ","
							 + SortId + "," 
							 + ZsCd + ",'"
							 + CUtil::HTMLConvDB(al->bezeichnung) + "','"
							 + al->bestform.GetFilename() + "','"
							 + al->mailvorlage.GetFilename() + "','"
							 + al->GetpreisStr() + "','"
							 + al->GetpreisbisStr() + "','"
							 + al->GetprozentualekostenStr() + "',"
							 + lang	+ ")");
			if (err) {
	 						 executeSQL((CString)"UPDATE "+ prefix + "PAYADD SET \
PAYID  = "  + AufId + ", \
SID   = "  + SortId + ",\
ZSCODE = "  + ZsCd + ", \
NAME   = '" + CUtil::HTMLConvDB(al->bezeichnung) + "', \
FORM   = '" + al->bestform.GetFilename()  + "', \
CUSTACK= '" + al->mailvorlage.GetFilename()  + "', \
PRICE  = '" + al->GetpreisStr()  + "', \
PRICELIMIT = '" + al->GetpreisbisStr()  + "', \
PRICEAD= '" + al->GetprozentualekostenStr()  + "', \
LANG = " + lang +  " \
WHERE PAYID = " + AufId);
			}
		}
		if (m_status_wnd->m_cancel) return;
		++ count;
		pdoc->myaufschlaglist.GetNext(p);
	}
}

void CDbReplication::WriteHaendlerAufschlag(CHaendlerData * h)
{
	CString buf,tmp;
	int err;
	POSITION p = h->haendleraufschlag.GetHeadPosition();
	while(p) {
		CHaendlerAufschlag* ha = h->haendleraufschlag.GetAt(p);
		if (isModifiedHaendlerAufschlag(ha)) {
			CString AufId; AufId.Format("%d",ha->AufschlagId);
			err = executeSQL((CString)"INSERT INTO "+ prefix + "MERPAY (PID,MID) VALUES ("
							 + AufId + ",'" + h->Gethid() + "')");
			if (err) {
	 						 executeSQL((CString)"UPDATE "+ prefix + "MERPAY SET \
PID   = "  + AufId + ", \
MID   ='"  + h->Gethid() + "' \
WHERE PID = " + AufId + " AND MID = '" + h->Gethid() + "'");
			}
		}
		if (m_status_wnd->m_cancel) return;
		h->haendleraufschlag.GetNext(p);
	}
}


void CDbReplication::WriteUser()
{
	CString buf,tmp;
	CString stmt; // für MultiInsert


	//Kunden schreiben
	if (pdoc->m_shop.dra_user) {
		Display("Datenreplizierung für Kunden ist deaktiviert.\r\n\r\n");
		return;
	}

	CString benutzerfelder;
	POSITION b = CUserData::extra_attrib_name.GetHeadPosition();
	while (b) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(b);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			benutzerfelder += ", " + an->name;
		}
		CUserData::extra_attrib_name.GetNext(b);
	}



	if (m_db_vend == CShop::MySQL)
		stmt = "REPLACE INTO " + prefix + "USR (\
HAENDLERID ,KUNDENNR,LOGIN,	PASSWORD , ANMERK,\
ANREDE,VORNAME,NAME,FIRMA,ORT,PLZ,STRASSE,\
EMAIL, TEL ,FAX , LKZ, RABATT, PFAKTOR, SUBC, CTYPE ,XCREATED, MODITIME " + benutzerfelder + ") VALUES ";
	else
		stmt = "INSERT INTO " + prefix + "USR (\
HAENDLERID ,KUNDENNR,LOGIN,	PASSWORD , ANMERK,\
ANREDE,VORNAME,NAME,FIRMA,ORT,PLZ,STRASSE,\
EMAIL, TEL ,FAX , LKZ, RABATT, PFAKTOR, SUBC, CTYPE ,XCREATED, MODITIME " + benutzerfelder + ") VALUES ";

 	POSITION p = pdoc->myuserlist.GetHeadPosition();
	while (p) { 
		CUserData* u = pdoc->myuserlist.GetAt(p);

		CString strCreated = "";
		CString strModified = "";
		strCreated.Format("%d", (time_t)u->Created.GetTime());
		strModified.Format("%d", (time_t)u->Modified.GetTime());

		BOOL bForceWritePasswords = FALSE;
		if ((liveview && pdoc->m_shop.m_bMD5PWDRewriteAllLiveviewPasswords) ||
			(!liveview && pdoc->m_shop.m_bMD5PWDRewriteAllOnlinePasswords)
		) {
			bForceWritePasswords = TRUE;
		}

		if (isModified(u) || bForceWritePasswords) {
			CString subcatstr ="";
			if (u->subcatids.GetCount() == 0) {
				subcatstr = "-1";
			} else {
				// Format "s1:s3:s4" Liste der gültigen Subcats für diesen Händler
				for (int i = 0; i < u->subcatids.GetCount(); ++i) {
					CString temp;
					temp.Format("%d:", u->subcatids[i]);
					subcatstr += temp;
				}
				// letzten ":" entfernen
				subcatstr = subcatstr.Left(subcatstr.GetLength() -1); 
			}

//			CString t; t.Format("%d",u->GetSubcat());

			CString ct; ct.Format("%d",u->cttype);

			CString pwd = u->GetPasswd();
			if (pdoc->m_shop.m_bMD5PWDOnline) {
				// Falls die Passwörter im WC schon verschlüsselt sind,
				// darf hier natürlich nicht noch ein 2. Mal verschlüsselt werden.
				if (!pdoc->m_shop.m_bMD5PWDWorkcenter) {
					pwd = CUtil::EncryptUserPassword(pwd);
				} else {
					//pwd = CUtil::HTMLConvDB(pwd); // Sonderzeichen dürfen nicht konvertiert werden
				}
			} else {
				//pwd = CUtil::HTMLConvDB(pwd); // Sonderzeichen dürfen nicht konvertiert werden
			}

			CString values = "('" + 
			(CString) u->GetHaendlerId() + "','" +
			u->GetIdNr() + "','" +
			CUtil::HTMLConvDB(u->GetLogin())  + "','" +
			pwd  + "','" +
			CUtil::HTMLConvDB(u->Getanmerkung()) + "','" +
			CUtil::HTMLConvDB(u->Getanrede()) + "','" +
			CUtil::HTMLConvDB(u->Getvorname()) + "','" +
			CUtil::HTMLConvDB(u->Getname()) + "','" +
			CUtil::HTMLConvDB(u->Getfirma()) + "','" +
			CUtil::HTMLConvDB(u->Getort())  + "','" +
			CUtil::HTMLConvDB(u->GetPLZ())  + "','" +
			CUtil::HTMLConvDB(u->Getstrasse())  + "','" +
			CUtil::HTMLConvDB(u->Getemail())  + "','" +
			CUtil::HTMLConvDB(u->Gettel())  + "','" +
			CUtil::HTMLConvDB(u->Getfax())  + "','" +
			CUtil::HTMLConvDB(u->GetLKZ())  + "','" +
			CUtil::HTMLConvDB(u->GetgeneralrabattStr()) + "','" + 
			CUtil::HTMLConvDB(u->GetpreisfaktorStr()) + "','" + 
			subcatstr + "'," + ct + ","
					 +  strCreated + ","
					 +  strModified + " "; 

			CString benutzerdaten;
			POSITION d = u->extra_attrib_data.GetHeadPosition();
			while (d) {
				CCatAttribData *ad = u->extra_attrib_data.GetAt(d);
				benutzerdaten += "," + ad->GetValueDB();
				u->extra_attrib_data.GetNext(d);
			}
			values += benutzerdaten + ")";

			CString UpdStr = (CString)"UPDATE "+ prefix + "USR SET \
HAENDLERID ='" +  u->GetHaendlerId() + "',\
KUNDENNR='" + u->GetIdNr() + "',\
LOGIN='" + CUtil::HTMLConvDB(u->GetLogin())  + "',\
PASSWORD='" + pwd + "',\
ANMERK='" + CUtil::HTMLConvDB(u->Getanmerkung()) + "',\
ANREDE='" + CUtil::HTMLConvDB(u->Getanrede()) + "',\
VORNAME='" + CUtil::HTMLConvDB(u->Getvorname()) + "',\
NAME='" + CUtil::HTMLConvDB(u->Getname()) + "',\
FIRMA='" + CUtil::HTMLConvDB(u->Getfirma()) + "',\
ORT='" + CUtil::HTMLConvDB(u->Getort())  + "',\
PLZ='" + CUtil::HTMLConvDB(u->GetPLZ())  + "',\
STRASSE='" + CUtil::HTMLConvDB(u->Getstrasse())  + "',\
EMAIL='" + CUtil::HTMLConvDB(u->Getemail())  + "',\
TEL='" + CUtil::HTMLConvDB(u->Gettel()) + "',\
FAX='" + CUtil::HTMLConvDB(u->Getfax()) + "',\
LKZ='" + CUtil::HTMLConvDB(u->GetLKZ()) + "',\
RABATT='" + CUtil::HTMLConvDB(u->GetgeneralrabattStr()) + "',\
PFAKTOR='" + CUtil::HTMLConvDB(u->GetpreisfaktorStr()) + "',\
SUBC='" + subcatstr + "',\
CTYPE =" + ct;

			UpdStr += ",XCREATED=" + strCreated;
			UpdStr += ",MODITIME=" + strModified;

			CString benutzerupdstr;
			POSITION p = u->extra_attrib_data.GetHeadPosition();
			while (p) {
				CCatAttribData *ad = u->extra_attrib_data.GetAt(p);
				benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB();
				u->extra_attrib_data.GetNext(p);
			}
			UpdStr+=  benutzerupdstr + " WHERE KUNDENNR ='"  + u->GetIdNr() + "'";
			MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
		}
		pdoc->myuserlist.GetNext(p);
		if (m_status_wnd->m_cancel) return;
	}
	MultiInsert(0,stmt,"",""); // Buffer leeren

	// Nur umsetzen, wenn die echte Transaktion vorbei ist.
	if (!m_simulate) {
		if (liveview && pdoc->m_shop.m_bMD5PWDRewriteAllLiveviewPasswords) {
			pdoc->m_shop.m_bMD5PWDRewriteAllLiveviewPasswords = FALSE;
			pdoc->SetModifiedFlag();
		} else if (!liveview && pdoc->m_shop.m_bMD5PWDRewriteAllOnlinePasswords) {
			pdoc->m_shop.m_bMD5PWDRewriteAllOnlinePasswords = FALSE;
			pdoc->SetModifiedFlag();
		}
	}
}

void CDbReplication::WriteAddress()
{
	CString buf,tmp;
	CString stmt; // für MultiInsert


	//Kunden schreiben
	if (pdoc->m_shop.dra_address) {
		Display("Datenreplizierung für Addressen ist deaktiviert.\r\n\r\n");
		return;
	}

	CString benutzerfelder;
	POSITION b = CAddressData::extra_attrib_name.GetHeadPosition();
	while (b) {
		CCatAttribName *an = CAddressData::extra_attrib_name.GetAt(b);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			benutzerfelder += ", " + an->name;
		}
		CAddressData::extra_attrib_name.GetNext(b);
	}

	if (m_db_vend == CShop::MySQL)
		stmt = "REPLACE INTO " + prefix + "ADR (\
ADDRESSNR, KUNDENNR, ADRTYPE, ANMERK,\
ANREDE,VORNAME,NAME,FIRMA,ORT,PLZ,STRASSE,\
EMAIL, TEL ,FAX , LKZ, ZUSATZ " + benutzerfelder + ") VALUES ";
	else
		stmt = "INSERT INTO " + prefix + "ADR (\
ADDRESSNR, KUNDENNR, ADRTYPE, ANMERK,\
ANREDE,VORNAME,NAME,FIRMA,ORT,PLZ,STRASSE,\
EMAIL, TEL ,FAX , LKZ, ZUSATZ " + benutzerfelder + ") VALUES ";

 	POSITION p = pdoc->myaddresslist.GetHeadPosition();
	while (p) { 
		CAddressData* a = pdoc->myaddresslist.GetAt(p);
		CString addressid;
		addressid=a->GetIdNr();
		CString adrtype;
		adrtype.Format("%d",a->GetAdrType());

		if (isModified(a)) {
			CString values = "('" + 
			addressid + "','" +
			CUtil::HTMLConvDB(a->Getkundennr())  + "'," +
			adrtype + " ,'" +
			CUtil::HTMLConvDB(a->Getanmerkung()) + "','" +
			CUtil::HTMLConvDB(a->Getanrede()) + "','" +
			CUtil::HTMLConvDB(a->Getvorname()) + "','" +
			CUtil::HTMLConvDB(a->Getname()) + "','" +
			CUtil::HTMLConvDB(a->Getfirma()) + "','" +
			CUtil::HTMLConvDB(a->Getort())  + "','" +
			CUtil::HTMLConvDB(a->GetPLZ())  + "','" +
			CUtil::HTMLConvDB(a->Getstrasse())  + "','" +
			CUtil::HTMLConvDB(a->Getemail())  + "','" +
			CUtil::HTMLConvDB(a->Gettel())  + "','" +
			CUtil::HTMLConvDB(a->Getfax())  + "','" +
			CUtil::HTMLConvDB(a->GetLKZ())  + "','" +
			CUtil::HTMLConvDB(a->Getzusatz())  + "'";

			CString benutzerdaten;
			POSITION d = a->extra_attrib_data.GetHeadPosition();
			while (d) {
				CCatAttribData *ad = a->extra_attrib_data.GetAt(d);
				benutzerdaten += "," + ad->GetValueDB();
				a->extra_attrib_data.GetNext(d);
			}
			values += benutzerdaten + ")";

			CString UpdStr = (CString)"UPDATE "+ prefix + "ADR SET \
ADDRESSNR ='" +  addressid + "',\
KUNDENNR='" + CUtil::HTMLConvDB(a->Getkundennr()) + "',\
ADRTYPE=" + adrtype + ",\
ANMERK='" + CUtil::HTMLConvDB(a->Getanmerkung()) + "',\
ANREDE='" + CUtil::HTMLConvDB(a->Getanrede()) + "',\
VORNAME='" + CUtil::HTMLConvDB(a->Getvorname()) + "',\
NAME='" + CUtil::HTMLConvDB(a->Getname()) + "',\
FIRMA='" + CUtil::HTMLConvDB(a->Getfirma()) + "',\
ORT='" + CUtil::HTMLConvDB(a->Getort())  + "',\
PLZ='" + CUtil::HTMLConvDB(a->GetPLZ())  + "',\
STRASSE='" + CUtil::HTMLConvDB(a->Getstrasse())  + "',\
EMAIL='" + CUtil::HTMLConvDB(a->Getemail())  + "',\
TEL='" + CUtil::HTMLConvDB(a->Gettel()) + "',\
FAX='" + CUtil::HTMLConvDB(a->Getfax()) + "',\
LKZ='" + CUtil::HTMLConvDB(a->GetLKZ()) + "',\
ZUSATZ='" + CUtil::HTMLConvDB(a->Getzusatz()) + "'";
			CString benutzerupdstr;
			POSITION p = a->extra_attrib_data.GetHeadPosition();
			while (p) {
				CCatAttribData *ad = a->extra_attrib_data.GetAt(p);
				benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB();
				a->extra_attrib_data.GetNext(p);
			}
			UpdStr+=  benutzerupdstr + " WHERE ADDRESSNR ='"  + a->GetIdNr() + "'";
			MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
		}
		pdoc->myaddresslist.GetNext(p);
		if (m_status_wnd->m_cancel) return;
	}
	MultiInsert(0,stmt,"",""); // Buffer leeren
}


void CDbReplication::WriteKIP()
{
	CString buf,tmp;
	CString stmt; // für MultiInsert


	//Kunden schreiben
	if (pdoc->m_shop.dra_kip) {
		Display("Datenreplizierung für KIP ist deaktiviert.\r\n\r\n");
		return;
	}

	CString benutzerfelder;
	POSITION b = CKip::extra_attrib_name.GetHeadPosition();
	while (b) {
		CCatAttribName *an = CKip::extra_attrib_name.GetAt(b);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			benutzerfelder += ", " + an->name;
		}
		CKip::extra_attrib_name.GetNext(b);
	}

	if (m_db_vend == CShop::MySQL)
		stmt = "REPLACE INTO " + prefix + "KIP (\
		ITEMID, KUNDENNR, USERITEM, PRICE, STAFP1, STAFM1,\
		STAFP2, STAFM2, STAFP3, STAFM3, STAFP4, STAFM4 " + benutzerfelder + ") VALUES ";
	else
		stmt = "INSERT INTO " + prefix + "KIP (\
		ITEMID, KUNDENNR, USERITEM, PRICE, STAFP1, STAFM1,\
		STAFP2, STAFM2, STAFP3, STAFM3, STAFP4, STAFM4 " + benutzerfelder + ") VALUES ";

 	POSITION p = pdoc->mykiplist.GetHeadPosition();
	while (p) { 
		CKip* a = pdoc->mykiplist.GetAt(p);
		CString itemid;
		itemid=a->GetIdNr();

		if (isModified(a)) {
			CString values = "('" + 
			itemid + "','" +
			CUtil::HTMLConvDB(a->getUserId())  + "','" +
			CUtil::HTMLConvDB(a->getUserItemStr()) + "','" +
			CUtil::HTMLConvDB(a->GetPrice()) + "','" +
			CUtil::HTMLConvDB(a->getStafp1()) + "','" +
			CUtil::HTMLConvDB(a->getStafm1()) + "','" +
			CUtil::HTMLConvDB(a->getStafp2()) + "','" +
			CUtil::HTMLConvDB(a->getStafm2()) + "','" +
			CUtil::HTMLConvDB(a->getStafp3()) + "','" +
			CUtil::HTMLConvDB(a->getStafm3()) + "','" +
			CUtil::HTMLConvDB(a->getStafp4()) + "','" +
			CUtil::HTMLConvDB(a->getStafm4()) + "'";

			CString benutzerdaten;
			POSITION d = a->extra_attrib_data.GetHeadPosition();
			while (d) {
				CCatAttribData *ad = a->extra_attrib_data.GetAt(d);
				benutzerdaten += "," + ad->GetValueDB();
				a->extra_attrib_data.GetNext(d);
			}
			values += benutzerdaten + ")";

			CString UpdStr = (CString)"UPDATE "+ prefix + "KIP SET \
ITEMID ='" +  itemid + "',\
KUNDENNR='" + CUtil::HTMLConvDB(a->getUserId()) + "',\
USERITEM =" + CUtil::HTMLConvDB(a->getUserItemStr()) + ",\
PRICE='"  + CUtil::HTMLConvDB(a->GetPrice()) + "',\
STAFP1='" + CUtil::HTMLConvDB(a->getStafp1()) + "',\
STAFM1='" + CUtil::HTMLConvDB(a->getStafm1()) + "',\
STAFP2='" + CUtil::HTMLConvDB(a->getStafp2()) + "',\
STAFM2='" + CUtil::HTMLConvDB(a->getStafm2())  + "',\
STAFP3='" + CUtil::HTMLConvDB(a->getStafp3())  + "',\
STAFM3='" + CUtil::HTMLConvDB(a->getStafm3())  + "',\
STAFP4='" + CUtil::HTMLConvDB(a->getStafp4())  + "',\
STAFM4='" + CUtil::HTMLConvDB(a->getStafm4()) + "'";

			CString benutzerupdstr;
			POSITION p = a->extra_attrib_data.GetHeadPosition();
			while (p) {
				CCatAttribData *ad = a->extra_attrib_data.GetAt(p);
				benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB();
				a->extra_attrib_data.GetNext(p);
			}
			UpdStr+=  benutzerupdstr + " WHERE ITEMID ='"  + a->GetIdNr() + "' AND KUNDENNR='" + a->getUserId() + "'";
			MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
		}
		pdoc->mykiplist.GetNext(p);
		if (m_status_wnd->m_cancel) return;
	}
	MultiInsert(0,stmt,"",""); // Buffer leeren
}



void CDbReplication::WriteOrder()
{
	CString buf,tmp;

#ifdef OL2
		return;
#endif


	//Bestellungen schreiben
	if (pdoc->m_shop.dra_orders) {
		Display("Datenreplizierung für Bestellungen ist deaktiviert.\r\n\r\n");
		return;
	}
	if (pdoc->mystats.IsEmpty()) return;

	CString stmt; // für MultiInsert

	COrderItemList *ol = &((pdoc->mystats.GetHead())->myorders);

	CString	benutzerfelder = "";


	POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
	CString komma = "";
	while (p) {
		CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
		if (an->datatype < CCatAttribName::BDD_MAX) { 
			// benutzerdef. Felder
			benutzerfelder += komma + an->name + " ";
		} else {
			// Standardfelder
			benutzerfelder += komma + an->colname + " ";
		}
		komma = ","; // nach erstem Duchlauf Komma einfügen
		COrderItem::extra_attrib_name.GetNext(p);
	}


//	Benutzerdef Felder des Kunden
	p = CUserData::extra_attrib_name.GetHeadPosition();
	while (p) {
		CCatAttribName *an = CUserData::extra_attrib_name.GetAt(p);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			benutzerfelder += ", " + an->name + " ";
		}
		CUserData::extra_attrib_name.GetNext(p);
	}

//	if (m_db_vend == CShop::MySQL)
//		stmt = "REPLACE INTO "+ prefix + "ORDERS ( " + benutzerfelder + ") VALUES ";
//	else
	// kein REPLACE damit SAVECART nicht gelöscht wird.
	stmt = "INSERT INTO "+ prefix + "ORDERS ( " + benutzerfelder + ") VALUES ";

	
	p = ol->GetHeadPosition();
	while (p) { 
		COrderItem* o = ol->GetAt(p);
		if (isModifiedOrder(o)) {
			
			// zuerst für INSERT/REPLACE
			CString values = "(" ;
			// Standardfelder
			CString stddaten;
			BOOL first = TRUE;
			POSITION p = COrderItem::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
				if (!first) 
					stddaten += ", " + o->GetDatabyNameforDB(an->colname) + " ";
				else
					stddaten +=  o->GetDatabyNameforDB(an->colname) + " ";
				first = FALSE;
				COrderItem::extra_attrib_name.GetNext(p);
			}
			// benutzerdef. Felder
			CString benutzerdaten;
			POSITION d = CUserData::extra_attrib_name.GetHeadPosition();
			while (d) {
				CCatAttribName *an = CUserData::extra_attrib_name.GetAt(d);
				if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
					benutzerdaten += "," +  o->GetDatabyNameforDB(an->name) + " ";
				}
				CUserData::extra_attrib_name.GetNext(d);
			}

			values += stddaten + benutzerdaten + ")";

			CString UpdStr = (CString)"UPDATE "+ prefix + "ORDERS SET ";
			CString stdupdstr ="";
			first = TRUE;
			p = COrderItem::extra_attrib_name.GetHeadPosition();
			while (p) {
				CCatAttribName *an = COrderItem::extra_attrib_name.GetAt(p);
				// Standardfelder
				if (first) 
					stdupdstr +=  an->colname + " = " + o->GetDatabyNameforDB(an->colname) ;
				else 
					stdupdstr += "," +  an->colname + " = " + o->GetDatabyNameforDB(an->colname) ;
	
				first = FALSE;
				COrderItem::extra_attrib_name.GetNext(p);
			}
			CString benutzerupdstr;
/*			p = o->extra_attrib_data.GetHeadPosition();
			while (p) {
				CCatAttribData *ad = o->extra_attrib_data.GetAt(p);
				benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB() + "";
				o->extra_attrib_data.GetNext(p);
			} */

			CString ordernr = o->GetDatabyNameforDB(CN_ORDERNR);
			UpdStr += stdupdstr + benutzerupdstr + " WHERE ORDERNR = " + ordernr;

			MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
		}
		ol->GetNext(p);
		if (m_status_wnd->m_cancel) return;
	}
	MultiInsert(0,stmt,"",""); // Buffer leeren

	{
		// Artikelpositionen
		CString stmt; // für MultiInsert
		p = ol->GetHeadPosition();
		while (p) { 
			COrderItem* o = ol->GetAt(p);
			if (isModifiedOrder(o)) 
				WriteOrderList(o,stmt);
			ol->GetNext(p);
		}
		MultiInsert(0,stmt,"",""); // Buffer leeren
	}
}


void CDbReplication::WriteOrderList(COrderItem *o, CString &stmt)
{
	CString buf,tmp;
	//Bestellungen schreiben
	if (pdoc->mystats.IsEmpty()) return;

	COrderListList *oposl = &(o->mylist)  ;

	CString benutzerfelder;
	POSITION b = COrderList::extra_attrib_name.GetHeadPosition();
	while (b) {
		CCatAttribName *an = COrderList::extra_attrib_name.GetAt(b);
		if (!an->name.IsEmpty() && (an->datatype < CCatAttribName::BDD_MAX)) {
			benutzerfelder += ", " + an->name;
		}
		COrderList::extra_attrib_name.GetNext(b);
	}


	if (m_db_vend == CShop::MySQL)
		stmt = "REPLACE INTO "+ prefix + "OITEMS (\
 ITEMID,ITEMLIST1,ITEMLIST2,ITEMMEMO1,ITEMMEMO2,POSITION,COUNT,PRICE,OTIME,SESSIONID,STATUS,ORDERNR"
+ benutzerfelder + ") VALUES ";
	else
	stmt = "INSERT INTO "+ prefix + "OITEMS (\
ITEMID,ITEMLIST1,ITEMLIST2,ITEMMEMO1,ITEMMEMO2,POSITION,COUNT,PRICE,OTIME,SESSIONID,STATUS,ORDERNR"
+ benutzerfelder + ") VALUES ";

	POSITION p = oposl->GetHeadPosition();


	while (p) { 
		COrderList* opos = oposl->GetAt(p);

		if (isModifiedOrder(opos)) {
			CString s; s.Format("%d",opos->status);
			CString l1; l1.Format("%d",opos->list1);
			CString l2; l2.Format("%d",opos->list2);
			CString position; position.Format("%d", opos->position);
			CString c; c.Format("%d",atoi(opos->count));
			CString ot; ot.Format("%d",o->rtime);
			CString pr; pr.Format("%d",CUtil::s2cent(opos->price));
			CString ordernr; ordernr.Format("%d", o->GetOrderNr());

			CString values;

			values = (CString)"('" +
            opos->baseid + "'," +
			l1  + "," +
			l2  + "," +
			"'" + CUtil::ConvDB(opos->memo1)  + "'," +
			"'" + CUtil::ConvDB(opos->memo2)  + "'," +
			position + "," +
			c   + "," +
			pr  + "," +
			ot  + ",'" +
			o->sessionid  + "'," + s + "," + ordernr;

			CString benutzerdaten;
			POSITION d = opos->extra_attrib_data.GetHeadPosition();
			while (d) {
				CCatAttribData *ad = opos->extra_attrib_data.GetAt(d);
				benutzerdaten += "," + ad->GetValueDB() + "";
				opos->extra_attrib_data.GetNext(d);
			}
			values += benutzerdaten + ")";

			CString UpdStr = (CString)"UPDATE "+ prefix + "OITEMS SET \
COUNT =" + c + ",\
PRICE =" + pr + ",\
STATUS =" + s;

			CString benutzerupdstr;
			POSITION p = opos->extra_attrib_data.GetHeadPosition();
			while (p) {
				CCatAttribData *ad = opos->extra_attrib_data.GetAt(p);
				benutzerupdstr += "," + ad->np->name + "=" + ad->GetValueDB() + "";
				opos->extra_attrib_data.GetNext(p);
			}
			UpdStr = UpdStr + benutzerupdstr;

			UpdStr+= " WHERE ORDERNR ="  + ordernr  
			+  " AND ITEMID ='" + opos->baseid + "'"
			+  " AND ITEMLIST1 =" + l1
			+  " AND ITEMLIST2 =" + l2
			+  " AND POSITION=" + position;

			MultiInsert(CShop::db_multi_insert[m_db_vend],stmt,values,UpdStr);
		}
		oposl->GetNext(p);
		if (m_status_wnd->m_cancel) return;
	}
}

//-----------------------------------------------------------------------------
// work functions

int CDbReplication::DoInserts(CString InsertStmt,int start, int count) {
	CString stmt;
	stmt = InsertStmt;
	for (int i=start; i < (start +count); ++i) {
		stmt += m_ValueStrings[i];
		//letzes , ohne Komma 
		if (i != ((start+count) - 1)) stmt += ",";
	}
	if (!count == 0) {
		int ret = executeSQL(stmt);
		return ret;
	}
	else return FALSE; // es wurde kein Statment ausgeführt
}


int CDbReplication::DoInsertUpdate (CString InsertStmt, int i) {
	CString stmt;
	int err = 0;
	stmt = InsertStmt + m_ValueStrings[i];
	if (executeSQL(stmt)) { // Fehler bei Insert, dann Update versuchen
		stmt = m_UpdateStrings[i];
		err = executeSQL(stmt);
	}
	return err;
}


void CDbReplication::MultiInsert(int max, CString InsertStmt, CString ValueString, CString CompleteUpdateStmt)
{
	static CString InsertString;
	int len;
//	if (m_simulate) return;
//	AfxMessageBox("InsertStmt: " + InsertStmt + "ValueString: " +ValueString + "CompleteUpdateStmt" + CompleteUpdateStmt);
	if (max == 0) { // buffer leeren
		if (m_icnt > 0) { // falls etwas drin steht
			if (!DoInserts(InsertStmt,0,m_icnt)) {
			} else { //bei Fehler einzeln wiederholen
			   for (int i=0; i < m_icnt; ++i)
				   DoInsertUpdate(InsertStmt,i);
			}
			m_icnt = 0;
			InsertString ="";
		}
	} else {
		m_ValueStrings[m_icnt] = ValueString;
		m_UpdateStrings[m_icnt] = CompleteUpdateStmt;
		InsertString += ValueString;
		len = InsertString.GetLength();
		if (len > (CShop::db_stmt_length[m_db_vend] - 300 - InsertStmt.GetLength())) {
			// falls Länge erreicht
			if (!DoInserts(InsertStmt,0,m_icnt )) {
					DoInsertUpdate(InsertStmt,m_icnt); //letzter
				} else { //bei Fehler einzeln wiederholen
				   for (int i=0; i <= m_icnt; ++i) DoInsertUpdate(InsertStmt,i);;
				}
				m_icnt = 0;
				InsertString ="";
		} else {
			++m_icnt;
		}
		if (m_icnt == max) { //fals Anzahl erreicht
				if (!DoInserts(InsertStmt,0,max)) {
				} else { //bei Fehler einzeln wiederholen
				   for (int i=0; i < max; ++i) DoInsertUpdate(InsertStmt,i);
				}
				m_icnt = 0;
				InsertString ="";
		}
	}
}

#include "autogenimage.h"

int CDbReplication::DoModal(BOOL W, int v, int lv) 
{
	Wait = W;
	verbose = v;
	liveview = lv;

	// close the database
	if (m_Database.IsOpen())
		m_Database.Close();

	// open the database
	if (pdb_name->GetLength()) {
		CString DSName = CUtil::GetDSN(*pdb_name);
		CString strWndTitle = "Datenbank Replikation";
		if (pdoc->m_shop.m_bSyncAutoGenImagesOnReplication) strWndTitle += " / Bildverarbeitung";
		// create Window
		m_status_wnd = new CDBStatusDlg(NULL, strWndTitle, TRUE);
		// Verhindert Absturz durch den möglichen Fokus im VPEEdit 
		m_status_wnd->SetRange(0,0);
		m_status_wnd->SetPos(0);
		m_status_wnd->SetActiveWindow();
		Display("Öffne Datenbank ...\r\n\r\n");    
		Display("Starte Simulation ...\r\n\r\n"); 
		m_status_wnd->UpdateWindow();
		Sleep(100);
		// Anzahl Statments ermitteln
		m_simulate = true;
		m_stmtcnt = 0;
		m_status_wnd->m_cancel = false;
		OnScript();
		if (pdoc->m_shop.m_bSyncAutoGenImagesOnReplication)
			m_autogencnt = pdoc->myitems.GetCount();
		else 
			m_autogencnt = 0;
		CString t;
		t.Format("Simulationsergebnis >= %d SQL-Statments\r\n\r\n",m_stmtcnt);
		Display("" + t + "", 0, 0, 0, 0, 1);
/*
#if defined _DEMO
		if (!lv) {
			if (m_stmtcnt > 200) {
				CUtil::ShowInvalidLicense("LE1007");
				return IDABORT;
			}
		} else {
			if (m_stmtcnt > 1000) {
				CUtil::ShowInvalidLicense("LE1008");
				return IDABORT;
			}
		}
#endif
*/
		m_status_wnd->SetRange(0,m_stmtcnt+m_autogencnt,1);

		if (!CUtil::IsGatewayConnect(*pdb_name)) { 		// bei Gateway kein Öffnen notwendig
				if (OpenDB()) {;}
				else return IDABORT;
		}


		//run Script
		m_simulate = false;
		m_stmtsim = m_stmtcnt;
		m_status_wnd->m_bwiederholen = true;
		m_status_wnd->m_bweiter =false;
		m_status_wnd->m_cancel = false;

		while (!m_status_wnd->m_bweiter) {
			if (m_status_wnd->m_bwiederholen) {
				m_stmtcnt = 0;

				// Erst Bilder erzeugen, damit evtl. andere Bilder auch in die DB eingetragen werden.
				if (pdoc->m_shop.m_bSyncAutoGenImagesOnReplication)
					CAutoGenImageUtil::synchronizeGeneratedFilesWithSrcs(pdoc, m_status_wnd);

				if (UpdateAllTables())
					OnScript();

				m_status_wnd->SetRange(0,m_stmtcnt+m_autogencnt,1);
				m_status_wnd->SetPos(m_stmtcnt);

				//100 % anzeigen
				m_status_wnd->SetPos(m_stmtcnt+m_autogencnt);

				//automatische Weiterschaltung
				if ( (!Wait) || ( ((CIstoolApp*) AfxGetApp())->AutoFlag) ) 
					m_status_wnd->m_bweiter = true;

				m_status_wnd->m_bwiederholen = false;
				m_status_wnd->m_cancel =false; 
			}
			m_status_wnd->PeekAndPump();
			if (m_status_wnd->m_cancel) return IDABORT;
			Sleep(20);
		}
		return IDOK;
	} else {
		AfxMessageBox((CString) "Es ist noch keine Datenbank eingerichtet\n"+
					  "legen Sie die Datenbank zunächst mit der Funktion \"Datenbank | DB anlegen\" an."
					  ,MB_ICONEXCLAMATION);
	}
	return IDABORT;	
}

bool CDbReplication::UpdateAllTables() {
	//CDatenbankErstellen dlg(this,&m_shop.m_loc_db_name,m_shop.db_loc_vend);
	//CDatenbankErstellen dlg(pISTOOLDOC, &pISTOOLDOC->m_shop.m_loc_db_name, pISTOOLDOC->m_shop.db_loc_vend);

	if (CUtil::IsGatewayConnect(*pdb_name)) { 		// bei Gateway komplette Funktion deaktivieren
		return true;
	}

	BOOL ol2 = CUtil::LicenseGetOL2(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey);

	CStringList stmts;
	CString prefix = CUtil::GetTablePrefix(pISTOOLDOC);
	BOOL schema_has_changed = false;

	if (m_Database.IsOpen())
			m_Database.Close();

	POSITION pos = m_pDBDefines->tableDefs.GetHeadPosition();
	while (pos) {
		CDBDefTable* pTable = m_pDBDefines->tableDefs.GetAt(pos);
		CColumns* p_tableCols = NULL;
		{
			if (!m_Database.IsOpen()) {
				if (!OpenDB(true)) {
					// Datenbank kann nicht geöffnet werden
					pISTOOLDOC->m_shop.myMsgBox("Datenbank kann nicht geöffnet werden");
					return false;
				}
			}
			CString insertAfter = "";
			
			if (p_tableCols) delete p_tableCols;
			p_tableCols = new CColumns(&m_Database);

			if (!p_tableCols->Open(NULL,NULL,pTable->name,NULL,CRecordset::snapshot)) {
				pISTOOLDOC->m_shop.myMsgBox("Informationen zu den Tabellenspalten können nicht ausgelesen werden");
				return false;
			}

			if (p_tableCols->IsEOF()) {
				CStringArray stmts;

				//CString stmt = pTable->getCreateStmt((CShop::db_vendor)m_db_vend); 
				//stmts.Add(stmt);
				//this->AddInfoLine(stmt);
				pTable->getCreateStmts(stmts, (CShop::db_vendor)m_db_vend);

				if (AfxMessageBox("Die Tabelle " + pTable->name + " konnte nicht gefunden werden.\nMöchten Sie diese jetzt anlegen?", MB_YESNO) == IDYES) {
					for (int i = 0; i < stmts.GetCount(); i++) {
						this->executeSQL(stmts[i]);
					}
				}

			} else {
				if (pTable->name != prefix + "KIP") { // KIP vorerst nicht modifizieren
					// Existierende Spalten einlesen
					CMapStringToString cols;		
					CStringArray colsToDelete;
					CStringArray stmts;
					CStringArray missingCols;
					//CStringArray missingIndexes;

					p_tableCols->MoveFirst();
					while (!p_tableCols->IsEOF())
					{
						cols.SetAt(p_tableCols->m_strColumnName, "1");
						if (!pTable->getColumnByName(p_tableCols->m_strColumnName)) {
							colsToDelete.Add(p_tableCols->m_strColumnName);
							stmts.Add(pTable->getDropColumnStmt(p_tableCols->m_strColumnName));
						}
						p_tableCols->MoveNext(); 
					}

					

					// Prüfen, ob alle bekannten Spalten existieren
					POSITION posT = pTable->columns.GetHeadPosition();
					while (posT) {
						CDBDefColumn* pCol = pTable->columns.GetAt(posT);
						CString tmp = "";
						if (cols.Lookup(pCol->colname, tmp)) {
							// ok
							//AfxTrace("col %10s: %s\n", pCol->colname, "yes");
						} else {
							// nicht gefunden!
							//AfxTrace("col %10s: %s\n", pCol->colname, "NO!");
							CString strInsert = "";
							CString coldef = "";
							
							coldef = pCol->getCreateStmt((CShop::db_vendor)m_db_vend);
				
							// Spalte an Position wird zb durch Access nicht unterstützt.
							// Letztlich sollte die Reihenfolge der Spalten aber auch egal sein.
							// Deshalb nur für MySQL aktivieren, denn dort wird diese Funktion unterstützt.
							if ((CShop::db_vendor)m_db_vend == CShop::db_vendor::MySQL) {

								if (insertAfter == "") {
									coldef += " FIRST";
								} else {
									coldef += " AFTER " + insertAfter + "";
								}

							}

							strInsert.Format("ALTER TABLE %s ADD COLUMN %s;", 
								pTable->name, coldef);
							stmts.Add(strInsert);
							missingCols.Add(pCol->colname);
							//this->AddInfoLine(strInsert);
						}

						insertAfter = pCol->colname;
						pTable->columns.GetNext(posT);
					}

					// Indizes prüfen
					///////////////////////////////////////////////////////////////////////////////////////////////
					// Indizes werden hier nicht dynamisch abgeglichen!
					// Grund: zum Vergleich müssten alle Indizes (auf PKs) einen eindeutigen Index-Namen haben.
					// Das ist aber insbesondere bei den PKs nicht der Fall bei alten Tabellen.
					// Somit würde ein zweiter unique index auf den PK gelegt werden...
					///////////////////////////////////////////////////////////////////////////////////////////////

					/*CMapStringToString idxs;
					CStatistics indexCols(&m_Database);
					indexCols.Open(0, 0, pTable->name, SQL_INDEX_ALL, SQL_ENSURE, CRecordset::snapshot);
					
					if (!indexCols.IsEOF()) {
						indexCols.MoveFirst();
						while (!indexCols.IsEOF())
						{
							//cols.SetAt(indexCols.m_strColumnName, "1");
							idxs.SetAt(indexCols.m_strIndexName, "1");
							//AfxTrace("%s, %i\n", indexCols.m_strIndexName, indexCols.m_fNonUnique);
							indexCols.MoveNext(); 
						}
					}

					indexCols.Close();

					POSITION posI = pTable->indexes.GetHeadPosition();
					while (posI) {
						CDBDefIndex* pIndex = pTable->indexes.GetAt(posI);

						//CString idx = pIndex->getCreateStmt();
						//this->AddInfoLine(idx);
						CString tmp = "";
						CString lookup = pIndex->indexname;
						if (lookup == "") lookup = "PRIMARY";
						if (!idxs.Lookup(lookup, tmp)) {
							// Index nicht angelegt!
							stmts.Add(pIndex->getCreateStmt((CShop::db_vendor)m_db_vend));
							missingIndexes.Add(lookup);
							//this->AddInfoLine(pIndex->getCreateStmt());
						}

						pTable->indexes.GetNext(posI);
					}
					*/
					// Datentypen prüfen?

					if (stmts.GetCount()) {
						schema_has_changed = true;
						// Nicht unterstütztes DBMS
						if (!this->m_pDBDefines->IsDBVendorSupported((CShop::db_vendor)m_db_vend)) {
							AfxMessageBox("Die Datenbank muss neu angelegt werden.\nsiehe Hauptmenü (Datenbank|Anlegen))");
							return false;
						}

						CString msg = "Die Tabellenstruktur der Shoptabellen muss aktualisieret werden.\n\nTabelle: " + pTable->name + "\n\n";
						if (colsToDelete.GetCount()) {
							msg += "Folgende Spalten werden gelöscht:\n";
							msg += "- " + CUtil::join("\n- ", &colsToDelete) + "\n\n";
						}
						if (missingCols.GetCount()) {
							msg += "Folgende Spalten werden angelegt:\n";
							msg += "- " + CUtil::join("\n- ", &missingCols) + "\n\n";
						}
						/*if (missingIndexes.GetCount()) {
							msg += "Folgende Indizes werden angelegt:\n";
							msg += "-" + CUtil::join("\n-", &missingIndexes) + "\n\n";
						}*/
		
						if (AfxMessageBox(msg + "Fortfahren?", MB_YESNO) == IDYES) {
							if (pTable->doNotReplicate) {
								CString msg = "ACHTUNG: Veränderung an der gesperrten Tabelle "  + pTable->name + " (Die Replizierung wurde für diese Tabelle abgeschaltet).\n\n" +
								"Das Hinzufügen von Spalten bei gesperrten Tabellen ist unkritisch, da der Inhalt der Tabelle "
								"erhalten bleibt.\n\n" +
								"Beim Löschen von Spalten geht der Inhalt der gelöschten Spalte verloren. Falls in dieser Spalte " +
								"also schon Inhalte hinterlegt sind, sollten Sie sicher sein, dass Sie diese Inhalte nicht " +
								"mehr benötigen.\n\n" + 
								"Bitte beachten Sie, dass dieser Vorgang abhängig von der Tabellengrösse einige Zeit dauern kann.\n\n";
								if (AfxMessageBox(msg + "Fortfahren?", MB_YESNO) == IDNO) {
									return false;
								}
							}
							CWaitCursor w;
							for (int i = 0; i < stmts.GetCount(); i++) {
								this->executeSQL(stmts[i]);
							}
						} else {
							AfxMessageBox("Die Datenbank muss neu angelegt werden.\nsiehe Hauptmenü (Datenbank|Anlegen))");
							return false;
						}
					} // if KIP
				}
/*				} else {
					this->Display("Datenreplizierung deaktiviert für Tabelle " + pTable->name + "\r\n");
				} */
			}
		}
		m_pDBDefines->tableDefs.GetNext(pos);
	}
	if (schema_has_changed) // Veränderungen an der Struktur mindestens einer Tabelle
	{ // Tabelle GLOBALS neu befüllen
		CStringArray mystmts;
		int nStmts = this->m_pDBDefines->getInsertStmtsGLOBAL(mystmts);
		for (int i = 0; i < nStmts; i++) {
			this->executeSQL(mystmts[i]);
		}
	}


	return true;
	//if (m_Database.IsOpen()) m_Database.Close();
}

BOOL  CDbReplication::OpenDB(BOOL reconnect) {
	CString DSName = CUtil::GetDSN(*pdb_name);
	int count = 0;
	int maxretry = 1;

	if (reconnect) maxretry = 50;

	if (m_Database.IsOpen())
		m_Database.Close();

	if (CUtil::IsDriverConnect(*pdb_name)) {
		//über Driver Connect gehen
		//z.B. Connect = "DRIVER={Microsoft Access Driver (*.mdb)};DBQ=C:\\test.mdb;FIL=MS Access;MaxBufferSize=2048;PageTimeout=5;";
		// wg. relativen Pfaden ins Projektverz. wechseln
		CString dir;
		CString data = pdoc->m_shop.m_Catalog;
		_getcwd(dir.GetBuffer(1024), 1024);
		_chdir(data);
		while (count < maxretry) {

			BOOL ret = FALSE;
			TRY
			{
				ret = m_Database.Open(NULL,FALSE,FALSE,*pdb_name);					
			}
			CATCH_ALL(e)
			{
				
			}
			END_CATCH_ALL
			if (ret) {
				_chdir(dir);
				return TRUE;
			}
			
			CString str;
			str.Format("Keine Verbindung Versuch %d von max %d",count,maxretry);
			Display(str + "\r\n", 0, 0, 0, RGB(255,0,0), 1);
			Sleep(3000);
			++count;
		}
		_chdir(dir);
		return FALSE;
	} else { // DSN
		while (count < maxretry) {
			BOOL ret = FALSE;
			TRY
			{
				ret = m_Database.Open(DSName,FALSE,FALSE,"ODBC;");					
			}
			CATCH_ALL(e)
			{
			}
			END_CATCH_ALL
			if (ret) {
				*pdb_name = m_Database.GetConnectEx();
				return TRUE;
			}
			CString str;
			str.Format("Keine Verbindung Versuch %d von max %d",count,maxretry);
			Display(str + "\r\n", 0, 0, 0, RGB(255,0,0), 1);
			Sleep(3000);
			++count;
		}
		return FALSE;
	}
}

int CDbReplication::executeSQL(CString stmstr)
{
	++m_stmtcnt;
	if (!m_simulate) {
		m_stmt = stmstr;
//		AfxMessageBox(stmstr);
		DoSQL();
		m_status_wnd->SetRange(0,m_stmtsim+count_doppelt+m_autogencnt,1);
		m_status_wnd->SetPos(m_stmtcnt);
		m_status_wnd->PeekAndPump();
		return m_err;
	} else {
		int len;
		if ((len = stmstr.GetLength()) > CShop::db_stmt_length[m_db_vend]) { //zu lang
			CString str;
			str.Format("Möglicherweise zu lang = %d Bytes", len);
			Display((CString)"Achtung: " + str + "\r\n" + stmstr + "\r\n", TRUE, 0, 0, RGB(255,0,0), 1); 
		}
	}
	return 0;
}


void CDbReplication::DoSQL()
{
	CString result;
	int err = 0;
	CString errstr;

	if (!CUtil::IsGatewayConnect(*pdb_name)) {
		try
		{
			m_Database.ExecuteSQL(m_stmt);
		}
		catch(CDBException *e)
		{
			if ((e->m_strStateNativeOrigin.Find("ative:1062") >= 0) //mySQL
			|| (e->m_strStateNativeOrigin.Find("ative:-1605") >= 0)) //Accesss 
			{ // insert Fehler wg. Duplicate Key
				err = -2;
			} else if ((e->m_strStateNativeOrigin.Find("Native:2006") >= 0) || 
				  (e->m_strStateNativeOrigin.Find("Native:2013") >= 0))
			{  //MySql Server has gone away (2006) Lost connection to MySQL server during query (2013)
				if (OpenDB(TRUE)) { // hat geklappt
					m_Database.ExecuteSQL(m_stmt); //letzter Versuch
				}
				err = e->m_nRetCode; errstr.Format("%d",err);
				result = e->m_strError + "\r\n" + e->m_strStateNativeOrigin;
			} else { 
				err = e->m_nRetCode; errstr.Format("%d",err);
				result = e->m_strError + "\r\n" + e->m_strStateNativeOrigin;
			}
		}
	} else { // SQL per Gateway posten
		err = CUtil::PostSQL(*pdb_name,&m_stmt,&errstr);
	}
	if (!err) { //Verbose: 0 knapp; 1 mittel; 2 ausführlich; 3 = kurz + doppelte
		++count_ok;
		if (verbose == 2) {
					Display(m_stmt);
					Display(result + "ok " + errstr + "\r\n");
		}
		if (verbose == 1) { Display(".");}
	} else {
		CString data;
		data = m_stmt + "\r\n--> " + errstr + " : " + result + "\r\n";
		pdoc->m_shop.myLogLine("db-stmterr",data);
		if ((err != -2) || (verbose == 1)) { // ! 1062
		   Display(m_stmt, 0, 0, 0, 0, 1);
		   if (err == -2) { // kein wirklicher Fehler (doppelt)
//			   Display(result + "na " + errstr + "\r\n", 0, 0, 0, RGB(0,0,0), 1);
		   } else {
			   Display(result + "na " + errstr + "\r\n", 0, 0, 0, RGB(255,0,0), 1);
		   }
		}
		if (err != -2) {
			++count_err;
		}  else {
			++count_doppelt;
			if (verbose == 3) {
				Display(m_stmt, 0, 0, 0, 0, 1);
				Display(result + "ok " + errstr + "\r\n", 0, 0, 0, RGB(0,0,0), 1);
			}
		}
	}
	if (((count_ok + count_err + count_doppelt) % 100) == 0) {
			CString str;
			str.Format("ok %d (d %d e %d)",count_ok, count_doppelt, count_err);
			Display (str, 0, 0, 0, 0, 1);	
	}
	m_err = err;
}

/***************** Checks für die Hinweis-Ausgaben *******************/

// Testen der Händler (TRUE=OK, FALSE=Fehler); neue Meldungen werden an strOut angehangen
BOOL CDbReplication::checkHaendler(CString& strOut) {
	BOOL bErr = FALSE;
	/* Sind bei einem Händler keine Zahlungsarten definiert? */
	POSITION p = pdoc->myhaendlerlist.GetHeadPosition();
	while(p) {
		CHaendlerData* hl = pdoc->myhaendlerlist.GetAt(p);
		
		if (hl->haendleraufschlag.IsEmpty()) {
			strOut += "Keine Zahlarten definiert für Händler: " + hl->Gethname() + "(" + hl->Gethid() + ")\r\n";
			bErr = TRUE;
		}
	
		pdoc->myhaendlerlist.GetNext(p);
	}
	return !bErr;
}
