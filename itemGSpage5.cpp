#include "stdafx.h"
#include "ItemGSPage5.h"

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

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CItemGSPage5, CPropertyPage)
/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemGSPage5
CItemGSPage5::CItemGSPage5() : CPropertyPageExt(CItemGSPage5::IDD)
{
	m_editid = IDC_DESCRIPTION4;	
	//{{AFX_DATA_INIT(CItemGSPage5)
	//}}AFX_DATA_INIT
}

CItemGSPage5::~CItemGSPage5()
{
}

void CItemGSPage5::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemGSPage5)
	DDX_Text(pDX, IDC_DESCRIPTION4, m_ergaenz3);
	DDX_Text(pDX, IDC_DESCRIPTION5, m_ergaenz4);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CItemGSPage5, CPropertyPage)
	//{{AFX_MSG_MAP(CItemGSPage5)
	ON_EN_CHANGE(IDC_DESCRIPTION4, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION5, OnChange)
	ON_EN_SETFOCUS(IDC_DESCRIPTION4,OnSetfocusDescription4)
	ON_EN_SETFOCUS(IDC_DESCRIPTION5,OnSetfocusDescription5)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CItemGSPage5::OnInitDialog() 
{
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemGSPage5::EnableDialog(BOOL show) {
	if (!show) {
		GetDlgItem(IDC_DESCRIPTION4)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION5)->EnableWindow(false);
	} else {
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
void CItemGSPage5::ResizeCtrls(int width,int height)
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



BOOL CItemGSPage5::OnSetActive() 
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

void CItemGSPage5::OnChange() 
{
	UpdateData();
	SetModified();
}

void CItemGSPage5::OnSetfocusDescription4() 
{
	m_editid = IDC_DESCRIPTION4;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    GetDlgItem(IDC_E1)->ShowWindow(TRUE);
    GetDlgItem(IDC_E2)->ShowWindow(FALSE);
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}

void CItemGSPage5::OnSetfocusDescription5() 
{
	m_editid = IDC_DESCRIPTION5;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    GetDlgItem(IDC_E2)->ShowWindow(TRUE);
    GetDlgItem(IDC_E1)->ShowWindow(FALSE);
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}
