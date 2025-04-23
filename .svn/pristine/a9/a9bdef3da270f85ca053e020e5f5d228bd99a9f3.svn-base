#include "stdafx.h"
#include ".\selobcache.h"
#include "istooldoc.h"
#include "tabview.h"
#include "istoolmview.h"
#include "resource.h"
#include "istoolrightview.h"
#include "artikeloptionenview.h"
#include "istoolrvsubkat.h"
#include "mainfrm.h"

CSelObCache::CSelObCache(CIstoolDoc* pdoc) {
	ASSERT(pdoc);
	m_pDoc = pdoc;
	// TODO: Behandlung für CFrame, CHaendlerData einbauen! --> Nicht nötig?!
	m_iSelIstoolView		= -1;
	m_iSelIstoolSubView		= -1;
	m_pPage					= NULL;
	m_pItem					= NULL;
	m_pSubItem				= NULL;
	// Selektierter Tab des TabViews (Kat / SubKat, Rest wird später nicht beachtet)
	m_iSelTab	= pdoc->m_pTabView->m_active;

	switch (m_iSelTab) {
	case IDS_TREE_KATALOG: {
		// Selektierte CPage holen
		m_pPage		= pdoc->m_pTabView->GetSelectedPage();
		// Selektiertes CItem aus dem CIstoolMView holen
		m_iSelIstoolView = pdoc->m_pMListView->m_IstoolView.GetSelectionMark();
		// Wenn gültiges Item selektiert, dann dessen Pointer speichern
		if (m_iSelIstoolView >= 0) {
			m_pItem	= (CItem*)pdoc->m_pMListView->m_IstoolView.GetItemData(m_iSelIstoolView);
		}
		break; }
	case IDS_TREE_SUBKATALOG: {
		// Siehe Katalog
		m_pPage		= pdoc->m_pTabView->GetSelectedSubPage();
		m_iSelIstoolSubView = pdoc->m_pMListView->m_IstoolSubView.GetSelectionMark();
		if (m_iSelIstoolSubView >= 0) {
			m_pSubItem	= (CItem*)pdoc->m_pMListView->m_IstoolSubView.GetItemData(m_iSelIstoolSubView);
		}
		break; }
	default: {
		m_iSelIstoolView		= -1;
		m_iSelIstoolSubView		= -1;
		m_pPage					= NULL;
		m_pItem					= NULL;
		m_pSubItem				= NULL;
		break; }
	}
}

CSelObCache::~CSelObCache(void)
{
}

// Stellt die Selektion im IstoolMView wieder her
int CSelObCache::RestoreMView(void)
{
	CIstoolMView* mView = m_pDoc->m_pMListView;
	// Das sind die Parameter die zum Itemchange benutzt werden
	NM_LISTVIEW hdr;
	hdr.uChanged = 8;
	hdr.uNewState = 3;
	hdr.uOldState = 0;
	LRESULT res;

	switch (m_iSelTab) {
	case IDS_TREE_KATALOG: 
		if (m_iSelIstoolView > -1) {	// War vor dem Wechsel etwas selektiert?
			mView->m_IstoolView.SetSelectionMark(m_iSelIstoolView);
			hdr.iItem = m_iSelIstoolView;

			// Wechsel des sel. Items simulieren, damit die schon eingebauten
			// Standardfunktionen aufgerufen werden.
			mView->OnItemchanged((NMHDR*)&hdr, &res);
		}
		break; 
	case IDS_TREE_SUBKATALOG: 
		if (m_iSelIstoolSubView > -1) {	// War vor dem Wechsel etwas selektiert?
			mView->m_IstoolSubView.SetSelectionMark(m_iSelIstoolSubView);
			hdr.iItem = m_iSelIstoolSubView;
			
			// Wechsel des sel. Items simulieren, damit die schon eingebauten
			// Standardfunktionen aufgerufen werden.
			mView->OnSubItemchanged((NMHDR*)&hdr, &res);
		}
		break; 
	default: 
		break;
	}
	return 0;
}

void CSelObCache::SaveSheets(void)
{
	// Speichern wenn gewünscht und resetten der Sheets
	m_pDoc->ResetRightViews();
	m_pDoc->SetModifiedFlag();
	
}