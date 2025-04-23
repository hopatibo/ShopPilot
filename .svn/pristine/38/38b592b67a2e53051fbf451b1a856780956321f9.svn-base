// OrderProp.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CatObj.h"
#include "IstoolDoc.h"
#include "propertypageext.h"
#include "IstoolRVMerch.h"
#include "mainfrm.h"

#include "HaendlerProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHaendlerProp

IMPLEMENT_DYNAMIC(CHaendlerProp, CPropertySheetExt)

CHaendlerProp::CHaendlerProp(CHaendlerData *h,CIstoolDoc *d, CWnd* pParentWnd)
	:CPropertySheetExt(IDS_PROPSHT_CAPTION1, pParentWnd)
{
		m_pHaendler = h;
		m_pDoc = d;
		AddPage(&m_page1);
		AddPage(&m_page3);
		AddPage(&m_page5);
		AddPage(&m_page6);
		AddPage(&m_page7);
		AddPage(&m_page8);
		AddPage(&m_page9);
		AddPage(&m_page10);
		m_page1.m_pSheet = this;
		m_page3.m_pSheet = this;
		m_page5.m_pSheet = this;
		m_page6.m_pSheet = this;
		m_page7.m_pSheet = this;
		m_page8.m_pSheet = this;
		m_page9.m_pSheet = this;
		m_page10.m_ps = this;
		m_VorlagenVerz = m_pDoc->m_shop.m_Catalog;
}

CHaendlerProp::~CHaendlerProp()
{
}


BEGIN_MESSAGE_MAP(CHaendlerProp, CPropertySheetExt)
	//{{AFX_MSG_MAP(CHaendlerProp)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein und entfernt diese.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CHaendlerProp 

BOOL CHaendlerProp::OnInitDialog() 
{
	BOOL bResult = CPropertySheetExt::OnInitDialog();
	
	CTabCtrl * pTab = GetTabControl();
	pTab->ModifyStyle(TCS_MULTILINE, 0);

	return bResult;
}

BOOL CHaendlerProp::saveData() {
	BOOL retval = TRUE;
	
	if (!m_pHaendler) return FALSE;

	if (retval = GetActivePage()->UpdateData(TRUE)) {
		m_pHaendler->Sethname(m_page1.m_name);
		m_pHaendler->Sethzusatz(m_page1.m_zusatz);
		CString c; c.Format("%d",m_page1.m_ident); 

		if (m_pHaendler->Gethid() != c) {
			if (m_pHaendler->Gethid() == m_pDoc->m_shop.lv_haendler) {
				// Auch den Händler für LiveView aktualisieren
				m_pDoc->m_shop.lv_haendler = c;
			}
		}

		m_pHaendler->Sethid(c);
        
		m_pHaendler->Sethemail(m_page1.m_email_order);
		//
		// Das taugt für die Darstellung im rechten View nicht
		// Ansonsten kommen Meldungen ("Wollen Sie Änderungen übernehmen") 
		// an Stellen wo es eigentlich nicht auftauchen sollte
		//
		/*// falls Reply leer, wird Wert vom Händler(order) übernommen
        if (m_page1.m_email_reply.IsEmpty())
        	m_pHaendler->Sethemailreply(m_page1.m_email_order);
        else
    	    m_pHaendler->Sethemailreply(m_page1.m_email_reply);*/
		m_pHaendler->Sethemailreply(m_page1.m_email_reply);

        m_pHaendler->Sethhaendler_ack(m_page1.m_vorlage_haendler);
		m_pHaendler->Sethkunde_ack(m_page1.m_vorlage_kunde);
		m_pHaendler->Sethlogo(m_page1.m_logo);
		m_pHaendler->Sethurl_hp(m_page1.m_url);
		m_pHaendler->Sethmsubj(m_page1.m_msubj);
		m_pHaendler->Sethcsubj(m_page1.m_csubj);
		m_pHaendler->SetSubcat(m_page1.m_subcatids); 

		m_pHaendler->Sethhaendler_ack2(m_page1.m_vorlage2_haendler);
		m_pHaendler->Sethemail2(m_page1.m_email2_order);
		m_pHaendler->Sethformemail(m_page1.m_email_formular);
	
		m_pHaendler->SetVersandKBetrag(m_page3.m_versandkbetrag)  ; 
		m_pHaendler->SetVersandKBis         (m_page3.m_versandkbis)    ; 
		m_pHaendler->Setversandk_immer_anz  (m_page3.m_vesand_immer_anz) ; 
		m_pHaendler->SetVersandKText        (m_page3.m_versandtext) ;

		m_pHaendler->SetMinderKBetrag      ( m_page6.m_versandkbetrag);   
		m_pHaendler->SetMinderKBis         ( m_page6.m_versandkbis) ;     
		m_pHaendler->Setminderk_immer_anz  ( m_page6.m_vesand_immer_anz) ;
		m_pHaendler->SetMinderKText		  ( m_page6.m_versandtext) ;     

		m_pHaendler->Setrabatt_immer_anz ( m_page5.m_rabattimmeranz) ;	 
		m_pHaendler->SetRabattAb         ( m_page5.m_rabattab) ;        
		m_pHaendler->SetRabattSatz       ( m_page5.m_rabattsatz) ;       
		m_pHaendler->SetRabattText       ( m_page5.m_rabatttext) ;     

		m_pHaendler->Setzahlungsk_immer_anz ( m_page7.m_zahlungsk_immer_anz);
		m_page7.saveZahlarten();

		m_pHaendler->Setbestelldaten_vorl( m_page8.m_bestelldaten_vorl);
		m_pHaendler->Setust_immer_anz ( m_page8.m_ust_immer_anz);
		m_pHaendler->Setust_netto_preise ( m_page8.m_ust_netto_preise);
		m_pHaendler->SetDefaultUser(m_page8.m_defuser);

		m_pHaendler->Sethimpdatei(m_page9.m_impdatei);
		// Impressum muss einzeilig sein, sonst kann später die 
		// Warenkorbdatei nicht korrekt eingelesen werden.
		m_page9.m_impressum.Replace("\r", "");
		m_page9.m_impressum.Replace("\n", "");
		m_pHaendler->Sethimpressum(m_page9.m_impressum);

		m_page10.SaveData();

	 	m_pDoc->SetModifiedFlag(TRUE);
	}
	return retval;
}

void CHaendlerProp::EnableAllCtrls(BOOL bEnable) {
	CWnd* pwnd = NULL;
}

BOOL CHaendlerProp::IsModified() {
	int iPages = GetPageCount();
	for (int i = 0; i < iPages; i++) {
		CPropertyPageExt* pp = GetPage(i);
		if (pp->m_hWnd) pp->UpdateData();
	}

	if (m_pHaendler) {	
		CArray<int, int> temp;
		temp.Copy(m_pHaendler->subcatids);

		if ((temp.GetCount() == 0) && (m_page1.m_subcatids.GetCount() == 1) && 
			(m_page1.m_subcatids[0] == -1)) {
			// Dieser Fall ist bei trinos_us aufgetreten.
			// Bei einem Händler war das Array subcatids nicht gesetzt,
			// was aber quasi heisst, dass der Hauptkatalog selektiert ist.
		} else {
			// Normale Vergleiche durchführen
			if (temp.GetCount() != m_page1.m_subcatids.GetCount()) {
				return TRUE;
			}
			for (int i = 0; i < temp.GetCount(); i++) {
				if (temp[i] != m_page1.m_subcatids[i]) {
					return TRUE;
				}
			}
		}
		if (m_page1.m_name != m_pHaendler->Gethname()) return TRUE;
		if (m_page1.m_zusatz != m_pHaendler->Gethzusatz()) return TRUE;
		if (m_page1.m_ident != atoi(m_pHaendler->Gethid())) return TRUE;
		if (m_page1.m_email_reply != m_pHaendler->Gethemailreply()) return TRUE;
		if (m_page1.m_email_order != m_pHaendler->Gethemail()) return TRUE;
		if (m_page1.m_vorlage_haendler != m_pHaendler->Gethhaendler_ack()) return TRUE;
		if (m_page1.m_vorlage_kunde != m_pHaendler->Gethkunde_ack()) return TRUE;
		if (m_page1.m_logo != m_pHaendler->Gethlogo()) return TRUE;
		if (m_page1.m_url != m_pHaendler->Gethurl_hp()) return TRUE;
		if (m_page1.m_VorlagenVerz != m_VorlagenVerz) return TRUE;
		if (m_page1.m_msubj != m_pHaendler->Gethmsubj()) return TRUE;
		if (m_page1.m_csubj != m_pHaendler->Gethcsubj()) return TRUE;
		if (m_page1.m_vorlage2_haendler != m_pHaendler->Gethhaendler_ack2()) return TRUE;
		if (m_page1.m_email2_order !=  m_pHaendler->hemail2) return TRUE;
		if (m_page1.m_email_formular != m_pHaendler->hformemail) return TRUE;

		if (m_page3.m_versandkbetrag    != m_pHaendler->m_VersandKBetrag   ) return TRUE;
		if (m_page3.m_versandkbis       != m_pHaendler->m_VersandKBis   ) return TRUE;
		if (m_page3.m_vesand_immer_anz  != m_pHaendler->m_versandk_immer_anz  ) return TRUE;
		if (m_page3.m_versandtext       != m_pHaendler->m_VersandKText   ) return TRUE;

		if (m_page6.m_versandkbetrag    != m_pHaendler->m_MinderKBetrag   ) return TRUE;
		if (m_page6.m_versandkbis       != m_pHaendler->m_MinderKBis   ) return TRUE;
		if (m_page6.m_vesand_immer_anz  != m_pHaendler->m_minderk_immer_anz  ) return TRUE;
		if (m_page6.m_versandtext       != m_pHaendler->m_MinderKText   ) return TRUE;

		if (m_page5.m_rabattimmeranz	  != m_pHaendler->m_rabatt_immer_anz) return TRUE;
		if (m_page5.m_rabattab          != m_pHaendler->m_RabattAb) return TRUE;
		if (m_page5.m_rabattsatz        != m_pHaendler->m_RabattSatz) return TRUE;
		if (m_page5.m_rabatttext        != m_pHaendler->m_RabattText) return TRUE;

		if (m_page7.m_zahlungsk_immer_anz != m_pHaendler->m_zahlungsk_immer_anz) return TRUE;
		if (m_page7.checkZahlarten()) return TRUE;

		if (m_page8.m_bestelldaten_vorl != m_pHaendler->m_bestelldaten_vorl.GetFilename()) return TRUE;
		if (m_page8.m_ust_immer_anz != m_pHaendler->m_ust_immer_anz) return TRUE;
		if (m_page8.m_ust_netto_preise != m_pHaendler->m_ust_netto_preise) return TRUE;
		if (m_page8.m_VorlagenVerz != m_VorlagenVerz) return TRUE;
		if (m_page8.m_defuser != m_pHaendler->DefaultUser) return TRUE;

		if (m_page9.m_VorlagenVerz != m_VorlagenVerz) return TRUE;
		if (m_page9.m_impdatei != m_pHaendler->Gethimpdatei()) return TRUE;
		if (m_page9.m_impressum != m_pHaendler->Gethimpressum()) return TRUE;

		if (m_page10.IsModified()) return TRUE;
	}

	return FALSE;
}

void CHaendlerProp::setData(BOOL update) 
{
	if (m_pHaendler) {	
		m_page1.m_name=m_pHaendler->Gethname();
		m_page1.m_zusatz=m_pHaendler->Gethzusatz();
		m_page1.m_ident=atoi(m_pHaendler->Gethid());
		m_page1.m_email_reply=m_pHaendler->Gethemailreply();
		m_page1.m_email_order=m_pHaendler->Gethemail();
		m_page1.m_vorlage_haendler=m_pHaendler->Gethhaendler_ack();
		m_page1.m_vorlage_kunde=m_pHaendler->Gethkunde_ack();
		m_page1.m_logo=m_pHaendler->Gethlogo();
		m_page1.m_url=m_pHaendler->Gethurl_hp();
		m_page1.m_VorlagenVerz = m_VorlagenVerz;
		m_page1.m_msubj = m_pHaendler->Gethmsubj();
		m_page1.m_csubj = m_pHaendler->Gethcsubj();


		CString hformemail;

		m_page1.m_vorlage2_haendler = m_pHaendler->hhaendler_ack2.GetFilename();
		m_page1.m_email2_order =  m_pHaendler->hemail2;
		m_page1.m_email_formular = m_pHaendler->hformemail;

		m_page1.m_subcatids.Copy(m_pHaendler->subcatids);
		m_page1.Updatelistbox();

		m_page3.m_versandkbetrag    = m_pHaendler->m_VersandKBetrag   ;
		m_page3.m_versandkbis       = m_pHaendler->m_VersandKBis   ;
		m_page3.m_vesand_immer_anz  = m_pHaendler->m_versandk_immer_anz  ;
		m_page3.m_versandtext       = m_pHaendler->m_VersandKText   ;

		m_page6.m_versandkbetrag    = m_pHaendler->m_MinderKBetrag   ;
		m_page6.m_versandkbis       = m_pHaendler->m_MinderKBis   ;
		m_page6.m_vesand_immer_anz  = m_pHaendler->m_minderk_immer_anz  ;
		m_page6.m_versandtext       = m_pHaendler->m_MinderKText   ;

		m_page5.m_rabattimmeranz	  = m_pHaendler->m_rabatt_immer_anz;
		m_page5.m_rabattab          = m_pHaendler->m_RabattAb; 
		m_page5.m_rabattsatz        = m_pHaendler->m_RabattSatz;
		m_page5.m_rabatttext        = m_pHaendler->m_RabattText;

		m_page7.m_zahlungsk_immer_anz = m_pHaendler->m_zahlungsk_immer_anz;
		m_page7.initZahlarten();

		m_page8.m_bestelldaten_vorl = m_pHaendler->m_bestelldaten_vorl.GetFilename();
		m_page8.m_ust_immer_anz = m_pHaendler->m_ust_immer_anz;
		m_page8.m_ust_netto_preise = m_pHaendler->m_ust_netto_preise;
		m_page8.m_VorlagenVerz = m_VorlagenVerz;
		m_page8.m_defuser = m_pHaendler->DefaultUser;

		m_page9.m_VorlagenVerz = m_VorlagenVerz;
		m_page9.m_impdatei = m_pHaendler->Gethimpdatei();
		m_page9.m_impressum = m_pHaendler->Gethimpressum();

		m_page10.haendler = m_pHaendler;
		m_page10.m_ps = this;
		m_page10.m_VorlagenVerz = m_VorlagenVerz;
		m_page10.SetInitialBuffer();
	}


	int iPages = GetPageCount();
	for (int i = 0; i < iPages; i++) {
		CPropertyPageExt* pp = GetPage(i);
		if (pp->m_hWnd) {
			pp->UpdateData(FALSE);
			pp->EnableDialog((BOOL)m_pHaendler);
		}
	}

	SetAllModified(false);
}

void CHaendlerProp::SetTitle(CString tit) {
	CIstoolRVMerch* pView = (CIstoolRVMerch*) pMFRAME->GetRightPaneView();
	pView->SetTitle(tit);	
}

void CHaendlerProp::SetAllModified(BOOL bModified)
{
	m_page1.SetModified(bModified);
	m_page3.SetModified(bModified);
	m_page5.SetModified(bModified);
	m_page6.SetModified(bModified);
	m_page7.SetModified(bModified);
	m_page8.SetModified(bModified);
	m_page9.SetModified(bModified);
}

void CHaendlerProp::SetHaendler(CHaendlerData *pHaendler)
{
	m_pHaendler = pHaendler;
}

