// PropertySheetExt.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "PropertySheetExt.h"
#include "PropertyPageExt.h"
#include ".\propertysheetext.h"
#include "viewtab.h"

// CPropertySheetExt

IMPLEMENT_DYNAMIC(CPropertySheetExt, CPropertySheet)
CPropertySheetExt::CPropertySheetExt(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

CPropertySheetExt::CPropertySheetExt(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
}

CPropertySheetExt::~CPropertySheetExt()
{
}


BEGIN_MESSAGE_MAP(CPropertySheetExt, CPropertySheet)
END_MESSAGE_MAP()


// CPropertySheetExt-Meldungshandler

/////////////////////////////////////////////////////////////////////////////
//	Sheet und Pages an Grösse von CArtikelOptionenView anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		sender				Wenn direkt von Page aufgerufen, die Page, sonst NULL
//		iBorderLeft			Linker Rand des Sheets (bzgl. CArtikelOptionenView)
//		...					...
/////////////////////////////////////////////////////////////////////////////
void CPropertySheetExt::Resize(CPropertyPageExt* sender, int iBorderLeft,
						int iBorderTop, int iBorderRight, int iBorderBottom)
{
	/* Reihenfolge der Wnd's:

	pTab (TabCtrl)	pPage (PropPage)
				\	/
				this	(Sheet)
				|
				parent	(CArtikelOptionenView)
				|
				parent->parent	(SplitterWnd) */

	//TRACE("Sender: 0x%06X, %d, %d, %d, %d\n", sender, iBorderLeft, iBorderTop, iBorderRight, iBorderBottom);
	CWnd* wnd1 = GetParent();
	CTabCtrl* pTab = GetTabControl();
	CPropertyPageExt* pPage;
	sender ? pPage = sender : pPage = GetActivePage();

	if (HasTabs(wnd1->GetRuntimeClass()))
		iBorderBottom += CVT_HEIGHT;
    
	int iTabHeight = 20;

	int iPageBorderLeft		= 10;
	int iPageBorderRight	= 10;
	int iPageBorderTop		= 15;
	int iPageBorderBottom	= 10;
	
	int iSheetBorderLeft	= 0;
	int iSheetBorderRight	= 0;
	int iSheetBorderTop		= 0;
	int iSheetBorderBottom	= 0;

	CRect rectMax;
	CRect rectSheet;
	CRect rectTab;
	CRect rectPage;
	CRect rectCur;

	CRect temp;
	pTab->GetItemRect(0, &temp);

	GetParent()->EnableScrollBarCtrl(SB_VERT, 0);
	
	iTabHeight = temp.Height();


	// Maximalen Bereich feststellen
	wnd1->GetWindowRect(&rectMax);

	// Ränder abziehen
	rectMax.left		+= iBorderLeft;
	rectMax.right		-= iBorderRight;
	rectMax.top			+= iBorderTop;
	rectMax.bottom		-= (iBorderBottom/* + PSEXT_BTNHEIGHT*/);
	
	rectSheet	= CRect(rectMax.left	+ iSheetBorderLeft,
						rectMax.top		+ iSheetBorderTop,
						rectMax.right	- iSheetBorderRight,
						rectMax.bottom	- iSheetBorderBottom);
	rectTab		= rectSheet;
	rectPage	= CRect(rectTab.left		+ iPageBorderLeft,
						rectTab.top			+ iPageBorderTop + iTabHeight,
						rectTab.right		- iPageBorderRight,
						rectTab.bottom		- iPageBorderBottom);

	wnd1->ScreenToClient(&rectSheet);
	this->ScreenToClient(&rectTab);
	this->ScreenToClient(&rectPage);

	// Dieses Sheet maximieren
	MoveWindow(&rectSheet, TRUE);
	pTab->MoveWindow(&rectTab, TRUE);

	if (pPage) {
		pPage->MoveWindow(&rectPage, TRUE);
		pPage->ResizeCtrls(rectPage.Width(),rectPage.Height());
	}
}

CPropertyPageExt* CPropertySheetExt::GetPage(int nPage) 
{
	return (CPropertyPageExt*) CPropertySheet::GetPage(nPage);
}

BOOL CPropertySheetExt::IsModified(void)
{
	int res = FALSE;
	
	for (int i = 0; i < GetPageCount(); i++) {
		CPropertyPageExt* p = GetPage(i);
		VERIFY(p);
		res |= p->IsModified();
	}

	return res;
}

void CPropertySheetExt::SetAllModified(BOOL bModified) {
	for (int i = 0; i < GetPageCount(); i++) {
		CPropertyPageExt* p = GetPage(i);
		VERIFY(p);
		p->SetModified(bModified);
	}
}

CPropertyPageExt* CPropertySheetExt::GetActivePage() {
	return (CPropertyPageExt*) CPropertySheet::GetActivePage();
}

// Test, ob Parentview die ViewTabs mitzeichnen muss
BOOL CPropertySheetExt::HasTabs(CRuntimeClass* pClass)
{
	ASSERT(pClass);
	// Bei den Subitems, Aufträgen und Kunden ist im View
	// der ViewTab enthalten. Deshalb muss bei der Anordnung
	// der Fensters jeweils die CVT_HEIGT des Tabs beachten!
	if ((CString)pClass->m_lpszClassName == "CIstoolRVKunden") return TRUE;
	if ((CString)pClass->m_lpszClassName == "CIstoolRVOrder") return TRUE;
	if ((CString)pClass->m_lpszClassName == "CIstoolRVSubkat") return TRUE;
	if ((CString)pClass->m_lpszClassName == "CIstoolRVMerch") return TRUE;
	if ((CString)pClass->m_lpszClassName == "CIstoolRVKip") return TRUE;

	return FALSE;
}

BOOL CPropertySheetExt::OnInitDialog()
{
	BOOL bResult = CPropertySheet::OnInitDialog();

	/* 
		Verhindert die "Endlosschleife" bei folgendem Verhalten
		1. Projekt öffnen
		2. Reiter "Auftrag"
		3. Reiter "Benutzerdef."
		4. Klick in eine Eigenschaft
		5. Klick unterhalb der Eigenschaft
		6. Klick KNAPP ÜBERHALB von LiveView
		7. Klick in OrderList
		8. Klick auf LiveView

		Siehe: Knowledge Base article Q149501
		http://support.microsoft.com/default.aspx?scid=KB;EN-US;Q149501
	*/
	ModifyStyleEx(0, WS_EX_CONTROLPARENT);
	
	return bResult;
}
