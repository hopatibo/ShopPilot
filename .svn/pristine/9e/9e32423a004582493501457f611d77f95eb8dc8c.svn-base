// PageSheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "resource.h"
#include "PageSheet.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPageSheet

IMPLEMENT_DYNAMIC(CPageSheet, CPropertySheet)

CPageSheet::CPageSheet(CShop* s, CWnd* pWndParent)
	 : CPropertySheet(IDS_PROPSHT_CAPTION2, pWndParent)
{
	shop = s;
	PageP[0] = (CPageP*) new CPageP(shop,IDS_PINHALT);
	PageP[1] = (CPageP*) new CPageP(shop,IDS_PZURUECK);
	PageP[2] = (CPageP*) new CPageP(shop,IDS_PWARENKORB);
	PageP[3] = (CPageP*) new CPageP(shop,IDS_PBESTELLEN);
	PageP[4] = (CPageP*) new CPageP(shop,IDS_PDETAIL);
	PageP[5] = (CPageP*) new CPageP(shop,IDS_PSBESTELLEN);
	PageP[6] = (CPageP*) new CPageP(shop,IDS_PSHOWWK);
	PageP[7] = (CPageP*) new CPageP(shop,IDS_PDELWK);
	PageP[8] = (CPageP*) new CPageP(shop,IDS_FAVHINZU);
	PageP[9] = (CPageP*) new CPageP(shop,IDS_FAVLOESCH);
	PageP[10]= (CPageP*) new CPageP(shop,IDS_DELART);

	for (int i = 0; i < CShop::M_LAST; ++i) {
		PageP[i]->m_nMakroIndex = i;
		PageP[i]->m_ident=shop->Makro[i].ident;
		PageP[i]->m_lstandard=shop->Makro[i].selected;
		PageP[i]->m_mindvtext=shop->Makro[i].Text[0];
		PageP[i]->m_miticon = shop->Makro[i].miticon;
		PageP[i]->m_mimage=shop->Makro[i].Text[1];
		PageP[i]->m_mbutton=shop->Makro[i].Text[2];
	}

	// Reihenfolge der Seiten bis Index 7 beibehalten
	for (int i = 0; i <= 7; i++) {
		AddPage(PageP[i]);
	}
	// Dann Artikel löschen einfügen
	AddPage(PageP[10]);
	// Und schliesslich die beiden Favouriten-Identifier
	AddPage(PageP[8]);
	AddPage(PageP[9]);
}

CPageSheet::~CPageSheet()
{
	for (int i = 0; i < CShop::M_LAST; ++i)
	delete PageP[i];
}


BEGIN_MESSAGE_MAP(CPageSheet, CPropertySheet)
	//{{AFX_MSG_MAP(CPageSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Zuordnungsmakros ein oder entfernt sie.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPageSheet -Behandlungsroutinen

BOOL CPageSheet::OnInitDialog()
{
	BOOL bResult = CPropertySheet::OnInitDialog();

	// Dem Eigenschaftsblatt.ein Vorschaufenster hinzufügen
	CRect rectWnd;
	GetWindowRect(rectWnd);
	SetWindowPos(NULL, 0, 0,
		rectWnd.Width() + 100,
		rectWnd.Height(),
		SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	CRect rectPreview(rectWnd.Width() + 15, 50,
		rectWnd.Width()+ 85, 120);

	m_wndPreview.Create(NULL, NULL, WS_CHILD|WS_VISIBLE,
		rectPreview, this, 0x1000);
 
	CenterWindow();
	UpdatePreview();
	return bResult;
}


int CPageSheet::DoModal() 
{
	int ret =  CPropertySheet::DoModal();
    if (ret == IDOK) {
		for (int i = 0; i < CShop::M_LAST; ++i) {
			shop->Makro[i].selected= PageP[i]->m_lstandard;
			shop->Makro[i].miticon = (PageP[i]->m_miticon == TRUE);
			shop->Makro[i].SetText(0,PageP[i]->m_mindvtext);
			shop->Makro[i].SetText(1,PageP[i]->m_mimage);
			shop->Makro[i].SetText(2,PageP[i]->m_mbutton);
		}
	}
	return ret;
}

void CPageSheet::UpdatePreview()
{
	CPageP* pCur = (CPageP*)GetActivePage();
	m_wndPreview.pg= pCur;
	m_wndPreview.hm= &(shop->Makro[pCur->m_nMakroIndex]);
	m_wndPreview.Invalidate();
	m_wndPreview.Invalidate();
	m_wndPreview.UpdateWindow();
}

BOOL CPageSheet::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo) 
{
	UpdatePreview();
	return CPropertySheet::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}
