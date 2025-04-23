// AListEditSheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "AListEditPage_simple.h"
#include "AListEditPage_adv.h"
#include ".\alisteditsheet.h"
#include "pilotini.h"


IMPLEMENT_DYNAMIC(CAListEditSheet, CPropertySheet)
CAListEditSheet::CAListEditSheet(CIstoolDoc *pDoc, LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	m_pDoc = pDoc;

	// Kopie der Listen anlegen, damit bei Abbruch der alte Zustand belassen werden kann!
	// Die Dialoge arbeiten nur mit der Kopie.
	POSITION pos = pDoc->myalists.GetHeadPosition();
	while (pos) {
		CAList* pAList = pDoc->myalists.GetAt(pos);
		CAList* pWork = new CAList();
		pWork->setIdNr(pAList->GetIdNr());
		pWork->setDescription(pAList->GetDescription());
		pWork->Created = pAList->Created;		// Damit nur Änderungen übertragen werden beim Veröffentlichen
		pWork->Modified = pAList->Modified;		// Damit nur Änderungen übertragen werden beim Veröffentlichen
		m_listWork.AddTail(pWork);
		pDoc->myalists.GetNext(pos);
	}
	
	m_pPage_simple = new CAListEditPage_simple(this);
	m_pPage_adv = new CAListEditPage_adv(this);

	this->AddPage(m_pPage_simple);
	this->AddPage(m_pPage_adv);

	m_pLastActivePage = NULL;
}

CAListEditSheet::~CAListEditSheet()
{
}


BEGIN_MESSAGE_MAP(CAListEditSheet, CPropertySheet)
END_MESSAGE_MAP()


// CAListEditSheet-Meldungshandler

INT_PTR CAListEditSheet::DoModal()
{
	// Welcher Modus war zuletzt ausgewählt?
	CString strUsePage = Cpilotini::GetProjectProfileString("workcenter","editlistsmode");
	if ((strUsePage == "") || (strUsePage == "simple")) {
		SetActivePage(m_pPage_simple);
	} else {
		SetActivePage(m_pPage_adv);
	}

	INT_PTR state = CPropertySheet::DoModal();
	if (state == IDOK) { // Falls Änderungen übernommen werden sollen
		CMapStringToOb delLists; // beinhaltet später die zu löschenden Listen, falls welche entfernt wurden

		POSITION pos = m_pDoc->myalists.GetHeadPosition();
		while (pos) {
			CAList* pList = m_pDoc->myalists.GetAt(pos);
			delLists.SetAt(CString(pList->GetIdNr()), NULL); // zum Löschen vormerken
			m_pDoc->myalists.GetNext(pos);
		}

		// Erst mal alle vorhanden Einträge löschen
		while (m_pDoc->myalists.GetCount()) { delete m_pDoc->myalists.RemoveTail(); }
		
		// und dann die Einträge aus der Arbeitskopie der Liste übernehmen
		while (m_listWork.GetCount()) {	
			CAList* pList = (CAList*)m_listWork.RemoveTail();
			m_pDoc->myalists.AddHead(pList); 
			delLists.RemoveKey(CString(pList->GetIdNr())); // Aktuelle Liste muss nicht! gelöscht werden
		}

		{
			POSITION pos = NULL; //delLists.GetStartPosition();
			CString key = "";
			CObject* val = NULL;

			if (!pISTOOLDOC->m_shop.dra_lists) {

				// Jetzt befinden sich nur noch die zu löschenden Keys im Hash
				for( pos = delLists.GetStartPosition(); pos != NULL; )
				{
					delLists.GetNextAssoc( pos, key, (CObject*&)val );
					#ifdef _DEBUG
					afxDump << "[+] Adding item to CDelAListList - " << key << ": " << val << "\n";
					#endif
					m_pDoc->myDelAListList.AddTail(new CDelAList(key));
				}

			}

		}
	} else {
		// Objekte der Liste Arbeitskopie löschen
		while (m_listWork.GetCount()) { delete m_listWork.RemoveTail(); }
	}

	// Modus speichern, damit Nutzer das nächste Mal wieder autom. in diesen Modus gelangt
	if (m_pLastActivePage == m_pPage_adv) {
		Cpilotini::WriteProjectProfileString("workcenter","editlistsmode","advanced");
	} else {
		Cpilotini::WriteProjectProfileString("workcenter","editlistsmode","simple");
	}

	this->RemovePage(m_pPage_adv);
	this->RemovePage(m_pPage_simple);

	delete m_pPage_adv;
	delete m_pPage_simple;

	return state;
}

#include "suchendlg.h"
#include "istoolmview.h"
BOOL CAListEditSheet::CheckItemsOnListDeletion(CString strListToDelete) {
	BOOL bFound = FALSE;
	POSITION pos = pISTOOLDOC->myitems.GetHeadPosition();
	while (pos) {
		CItem* pItem = pISTOOLDOC->myitems.GetAt(pos);
		if (pItem->GetListbox1() == strListToDelete || pItem->GetListbox2() == strListToDelete) {
			bFound = TRUE;
			break;
		}
		pISTOOLDOC->myitems.GetNext(pos);
	}

	if (!bFound) return TRUE;

	CSuchenDlg* pDlg = new CSuchenDlg();
	pDlg->m_suchbegriff = strListToDelete;
	pDlg->m_lists = TRUE;
	pDlg->m_bHideLinkItems = TRUE;

	pISTOOLDOC->m_pMListView->showViewSearchResults(pDlg);

	delete pDlg;
	return FALSE;
}
