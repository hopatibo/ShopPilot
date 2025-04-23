// HaendlerZahlartAusw1.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "HaendlerZahlartAusw1.h"
#include "catobj.h"
#include "haendlerprop.h"
#include "istooldoc.h"
#include ".\haendlerzahlartausw1.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CHaendlerZahlartAusw 

IMPLEMENT_DYNCREATE(CHaendlerZahlartAusw, CPropertyPage)

CHaendlerZahlartAusw::CHaendlerZahlartAusw() : CPropertyPageExt(CHaendlerZahlartAusw::IDD)
{
}

CHaendlerZahlartAusw::~CHaendlerZahlartAusw()
{
	while (m_zahlarten.GetCount()) delete m_zahlarten.RemoveTail();
}

void CHaendlerZahlartAusw::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHaendlerZahlartAusw)
	DDX_Control(pDX, IDC_ZAHLARTLIST, m_zahlartlist);
	DDX_Check(pDX, IDC_ZAHLUNGSK_IMMER_ANZ, m_zahlungsk_immer_anz);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHaendlerZahlartAusw, CPropertyPage)
	//{{AFX_MSG_MAP(CHaendlerZahlartAusw)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CHaendlerZahlartAusw 

BOOL CHaendlerZahlartAusw::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CHaendlerZahlartAusw::UpdateHaendlerAufschlag(int check, int id) {
	POSITION hap = m_pSheet->m_pHaendler->haendleraufschlag.GetHeadPosition();
	BOOL found = false;
	CHaendlerAufschlag *ha;

	// Aufschlag suchen
	while (hap) {
		ha = m_pSheet->m_pHaendler->haendleraufschlag.GetAt(hap);
		if (ha->AufschlagId ==	id) {
			found = true; break; }
		m_pSheet->m_pHaendler->haendleraufschlag.GetNext(hap);
	}

	// Gefunden: aktualisieren
	if ((found) && check) ha->SetAufschlagId(id);

	// Gefunden: löschen
	if ((found) && !check) {
		m_pSheet->m_pHaendler->haendleraufschlag.RemoveAt(hap);
		ha->HaendlerId = m_pSheet->m_pHaendler->Gethid(); //für CDelHaendlerAufschlag
		delete ha;
	}

	// Nicht gefunden: neu anlegen
	if (!found && check) {
		CHaendlerAufschlag *ha = new CHaendlerAufschlag;
		m_pSheet->m_pHaendler->haendleraufschlag.AddHead(ha);
		ha->SetAufschlagId(id);
	}
}

void CHaendlerZahlartAusw::EnableDialog(BOOL show) {
	CArray<int, int> ctrls;
	ctrls.Add(IDC_ZAHLUNGSK_IMMER_ANZ);
	
	for (int i = 0; i < ctrls.GetCount(); i++) {
		GetDlgItem(ctrls[i])->EnableWindow(show);
	}

	m_zahlartlist.EnableWindow(show);
}
BOOL CHaendlerZahlartAusw::OnSetActive()
{
	EnableDialog((BOOL)m_pSheet->m_pHaendler);
	UpdateDataZahlarten(FALSE);
	return CPropertyPageExt::OnSetActive();
}

void CHaendlerZahlartAusw::initZahlarten() {
	// Evtl. alte Daten löschen
	while (m_zahlarten.GetCount()) delete m_zahlarten.RemoveTail();
    // Leichen löschen CHaendlerAufschlag die zu keiner Zahlart mehr gehören
    // Wie die rein kommen ist bisher noch nicht geklärt,
	// möglicherweise ist es auch ein mittlerweile korrigierte Fehler 
	POSITION hap = m_pSheet->m_pHaendler->haendleraufschlag.GetTailPosition();
	while (hap) {
		CHaendlerAufschlag *ha  = m_pSheet->m_pHaendler->haendleraufschlag.GetAt(hap);
		POSITION p = m_pSheet->m_pDoc->myaufschlaglist.GetHeadPosition();
		bool found = false;
		while(p) {
			CAufschlag *auf = m_pSheet->m_pDoc->myaufschlaglist.GetAt(p);
			if (ha->AufschlagId ==	auf->AufschlagId) {
				found = true;
				break;
			}
			m_pSheet->m_pDoc->myaufschlaglist.GetNext(p);
		}
		if (!found) {
			m_pSheet->m_pHaendler->haendleraufschlag.RemoveAt(hap);
			ha->HaendlerId = m_pSheet->m_pHaendler->Gethid(); //für CDelHaendlerAufschlag
			delete ha;
		}
		m_pSheet->m_pHaendler->haendleraufschlag.GetPrev(hap);
	}

	CAufschlag *auf;
	POSITION p = m_pSheet->m_pDoc->myaufschlaglist.GetHeadPosition();
	while(p) {
		auf = m_pSheet->m_pDoc->myaufschlaglist.GetAt(p);
		CString text = auf->bezeichnung + " (" + auf->zakommentar + ")";
		
		CZahlartInfo* pInfo = new CZahlartInfo();
		pInfo->strName = text;
		pInfo->nId = auf->AufschlagId;
		pInfo->bActive = FALSE;
		pInfo->bInitialActive = FALSE;
		
		POSITION hap = m_pSheet->m_pHaendler->haendleraufschlag.GetHeadPosition();
		while (hap) {
			CHaendlerAufschlag *ha  = m_pSheet->m_pHaendler->haendleraufschlag.GetAt(hap);
			if (ha->AufschlagId ==	auf->AufschlagId) {
				pInfo->bInitialActive = TRUE;
				pInfo->bActive = TRUE;
				break;
			}
			m_pSheet->m_pHaendler->haendleraufschlag.GetNext(hap);
		}

		TRACE("initZahlarten - id=%d ca=%d ia=%d name=%s\n",
			pInfo->nId, pInfo->bActive, pInfo->bInitialActive, pInfo->strName);

		// Eintrag speichern
		m_zahlarten.AddTail(pInfo);

		m_pSheet->m_pDoc->myaufschlaglist.GetNext(p);
	}

	UpdateDataZahlarten(FALSE);
}

void CHaendlerZahlartAusw::resetZahlarten() {
	POSITION pos = m_zahlarten.GetHeadPosition();
	while (pos) {
		CZahlartInfo* pInfo = m_zahlarten.GetAt(pos);
		pInfo->bActive = pInfo->bInitialActive;
		m_zahlarten.GetNext(pos);
	}
	UpdateDataZahlarten(FALSE);
}

void CHaendlerZahlartAusw::UpdateDataZahlarten(BOOL bSave) {
	if (!m_hWnd) return;
	
	if (bSave) { // Einlesen in Datenstruktur
		POSITION pos = m_zahlarten.GetHeadPosition();
		while (pos) {
			CZahlartInfo* pInfo = m_zahlarten.GetAt(pos);
			int nIndex = m_zahlartlist.FindStringExact(0, pInfo->strName);
			if (nIndex > -1) {
				// Falls nicht vorhanden alles so lassen wie es war
				pInfo->bActive = m_zahlartlist.GetCheck(nIndex);
			}
			m_zahlarten.GetNext(pos);
		}
	} else { // Ausgeben der Daten
		m_zahlartlist.ResetContent();
		POSITION pos = m_zahlarten.GetHeadPosition();
		while (pos) {
			CZahlartInfo* pInfo = m_zahlarten.GetAt(pos);
			int nIndex = m_zahlartlist.AddString(pInfo->strName);
			m_zahlartlist.SetCheck(nIndex, pInfo->bActive);
			m_zahlarten.GetNext(pos);
		}
	}
}

BOOL CHaendlerZahlartAusw::checkZahlarten() {
	if (!m_hWnd) return FALSE;
	if (!m_pSheet->m_pHaendler) return FALSE;

	UpdateDataZahlarten();
	
	POSITION pos = m_zahlarten.GetHeadPosition();
	while (pos) {
		CZahlartInfo* pInfo = m_zahlarten.GetAt(pos);
		if (pInfo->bActive != pInfo->bInitialActive) return TRUE;
		m_zahlarten.GetNext(pos);
	}

	return FALSE;
}

BOOL CHaendlerZahlartAusw::saveZahlarten() {
	if (!m_hWnd) return FALSE;
	if (!m_pSheet->m_pHaendler) return FALSE;

	UpdateDataZahlarten(TRUE);

	POSITION pos = m_zahlarten.GetHeadPosition();
	while (pos) {
		CZahlartInfo* pInfo = m_zahlarten.GetAt(pos);
		int i = m_zahlartlist.FindStringExact(0, pInfo->strName);
		UpdateHaendlerAufschlag(pInfo->bActive, pInfo->nId);
		m_zahlarten.GetNext(pos);
	}

	initZahlarten();

	return TRUE;
}

BOOL CHaendlerZahlartAusw::OnKillActive()
{
	UpdateDataZahlarten();

	return CPropertyPageExt::OnKillActive();
}
