#include "stdafx.h"
#include "ItemPage5.h"

#include "FileDialogs.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include "pilotini.h"
#include <process.h>
#include "shop.h"
#include ".\itempage5.h"
#include "texteditorpopup.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CItemPage5, CPropertyPage)
/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemPage5
CItemPage5::CItemPage5() : CPropertyPageExt(CItemPage5::IDD)
{
	m_editid = IDC_DESCRIPTION4;	
	//{{AFX_DATA_INIT(CItemPage5)
	//}}AFX_DATA_INIT
	m_bmpActive.LoadBitmap(IDB_STIFT);
	m_bmpInactive.LoadBitmap(IDB_STIFT_INACTIVE);
}

CItemPage5::~CItemPage5()
{
}

void CItemPage5::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemPage5)
	DDX_Text(pDX, IDC_DESCRIPTION4, m_ergaenz3);
	DDX_Text(pDX, IDC_DESCRIPTION5, m_ergaenz4);
	DDX_Text(pDX, IDC_STAFP1, m_stafp1);
	DDX_Text(pDX, IDC_SATFP2, m_stafp2);
	DDX_Text(pDX, IDC_SATFP3, m_stafp3);
	DDX_Text(pDX, IDC_STAFP4, m_stafp4);
	DDX_Text(pDX, IDC_STAFM1, m_stafm1);
	DDX_Text(pDX, IDC_STAFM2, m_stafm2);
	DDX_Text(pDX, IDC_STAFM3, m_stafm3);
	DDX_Text(pDX, IDC_STAFM4, m_stafm4);
	DDX_Control(pDX, IDC_E1, m_ctrlE1);
	DDX_Control(pDX, IDC_E2, m_ctrlE2);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CItemPage5, CPropertyPage)
	//{{AFX_MSG_MAP(CItemPage5)
	ON_EN_CHANGE(IDC_STAFM1, OnChange)
	ON_EN_CHANGE(IDC_STAFM2, OnChange)
	ON_EN_CHANGE(IDC_STAFM3, OnChange)
	ON_EN_CHANGE(IDC_STAFM4, OnChange)
	ON_EN_CHANGE(IDC_STAFP1, OnChange)
	ON_EN_CHANGE(IDC_SATFP2, OnChange)
	ON_EN_CHANGE(IDC_SATFP3, OnChange)
	ON_EN_CHANGE(IDC_STAFP4, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION4, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION5, OnChange)
	ON_EN_SETFOCUS(IDC_DESCRIPTION4,OnSetfocusDescription4)
	ON_EN_SETFOCUS(IDC_DESCRIPTION5,OnSetfocusDescription5)
	//}}AFX_MSG_MAP
	ON_STN_CLICKED(IDC_E1, OnStnClickedE1)
	ON_STN_CLICKED(IDC_E2, OnStnClickedE2)
END_MESSAGE_MAP()

BOOL CItemPage5::OnInitDialog() 
{
	UpdateData(FALSE);
	if (m_ps->m_pdoc->m_shop.staffel_prozent) {
		GetDlgItem(IDC_PREISPROZENT)->SetWindowText("Prozent");
	}

	m_ctrlE1.ActivateTooltip("Texteditor öffnen");
	m_ctrlE2.ActivateTooltip("Texteditor öffnen");

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemPage5::EnableDialog(BOOL show) {
	if (!show) {
		GetDlgItem(IDC_STAFM1)->EnableWindow(false);
		GetDlgItem(IDC_STAFP1)->EnableWindow(false);
		GetDlgItem(IDC_STAFM2)->EnableWindow(false);
		GetDlgItem(IDC_SATFP2)->EnableWindow(false);
		GetDlgItem(IDC_STAFM3)->EnableWindow(false);
		GetDlgItem(IDC_SATFP3)->EnableWindow(false);
		GetDlgItem(IDC_STAFM4)->EnableWindow(false);
		GetDlgItem(IDC_STAFP4)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION4)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION5)->EnableWindow(false);
	} else {
		GetDlgItem(IDC_STAFM1)->EnableWindow(true);
		GetDlgItem(IDC_STAFP1)->EnableWindow(true);
		GetDlgItem(IDC_STAFM2)->EnableWindow(true);
		GetDlgItem(IDC_SATFP2)->EnableWindow(true);
		GetDlgItem(IDC_STAFM3)->EnableWindow(true);
		GetDlgItem(IDC_SATFP3)->EnableWindow(true);
		GetDlgItem(IDC_STAFM4)->EnableWindow(true);
		GetDlgItem(IDC_STAFP4)->EnableWindow(true);
		GetDlgItem(IDC_DESCRIPTION4)->EnableWindow(true);
		GetDlgItem(IDC_DESCRIPTION5)->EnableWindow(true);
	}
	UpdateData(false);
}

/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemPage5::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_DESCRIPTION4);
	CWnd* d2 = GetDlgItem(IDC_DESCRIPTION5);
	ASSERT(d1 && d2);
	
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d1->MoveWindow(&pr);

	d2->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d2->MoveWindow(&pr);
}



BOOL CItemPage5::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
	if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) {
			m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
			CString txt;
			GetDlgItem(m_editid)->GetWindowText(txt);
			// Text des Feldes in CCEditView eintragen
			m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
	}
	
	if (m_ps->GetItem())
		EnableDialog(!m_ps->GetItem()->GetLink());
	else 
		EnableDialog(FALSE);

		GetDlgItem(IDC_ERGAENZUNG3)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ3)
	);
	GetDlgItem(IDC_ERGAENZUNG4)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ4)
	);

	return status;
}

void CItemPage5::OnChange() 
{
	UpdateData();
	SetModified();
}

void CItemPage5::OnSetfocusDescription4() 
{
	m_editid = IDC_DESCRIPTION4;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    ((CStatic*)GetDlgItem(IDC_E1))->SetBitmap(HBITMAP(m_bmpActive));
	((CStatic*)GetDlgItem(IDC_E2))->SetBitmap(HBITMAP(m_bmpInactive));
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}

void CItemPage5::OnSetfocusDescription5() 
{
	m_editid = IDC_DESCRIPTION5;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    ((CStatic*)GetDlgItem(IDC_E2))->SetBitmap(HBITMAP(m_bmpActive));
	((CStatic*)GetDlgItem(IDC_E1))->SetBitmap(HBITMAP(m_bmpInactive));
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}

void CItemPage5::OnStnClickedE1()
{
	UpdateData(TRUE);
	CTextEditorPopup dlg(&this->m_ergaenz3, m_pdoc, "Artikel " + (CString)m_ps->GetItem()->GetIdNr()  + ": Ergänzung 3");
	if (dlg.DoModal() == IDOK) {
		SetModified(dlg.GetModify());
		m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(m_ergaenz3);
		UpdateData(FALSE);
	}
}

void CItemPage5::OnStnClickedE2()
{
	UpdateData(TRUE);
	CTextEditorPopup dlg(&this->m_ergaenz4, m_ps->m_pdoc, "Artikel " + (CString)m_ps->GetItem()->GetIdNr()  + ": Ergänzung 4");
	if (dlg.DoModal() == IDOK) {
		SetModified(dlg.GetModify());
		m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(m_ergaenz4);
		UpdateData(FALSE);
	}
}
