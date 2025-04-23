#include "stdafx.h"
#include "ItemPage2.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include "FileDialogs.h"
#include <process.h>
#include "util.h"
#include "pilotini.h"
#include ".\itempage2.h"
#include "texteditorpopup.h"
#include "autogenimage.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CItemPage2, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemPage2
CItemPage2::CItemPage2() : CPropertyPageExt(CItemPage2::IDD)
{
	//{{AFX_DATA_INIT(CItemPage2)
	m_detailtext = _T("");
	m_dpicture = _T("");
	m_template = _T("");
	//}}AFX_DATA_INIT
	m_editid = IDC_DETAILTEXT;
	m_bDPictureAutoGenImg = FALSE;
}

CItemPage2::~CItemPage2()
{
}

void CItemPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemPage2)
	DDX_Text(pDX, IDC_DETAILTEXT, m_detailtext);
	DDX_Text(pDX, IDC_PICTURE, m_dpicture);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Control(pDX, IDC_E1, m_ctrlE1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItemPage2, CPropertyPage)
	//{{AFX_MSG_MAP(CItemPage2)
	ON_BN_CLICKED(IDC_BILD_AUSW, OnBildAusw)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITICON, OnEditicon)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	ON_EN_CHANGE(IDC_PICTURE, OnChange)
	ON_EN_CHANGE(IDC_TEMPLATE, OnChange)
	ON_EN_CHANGE(IDC_DETAILTEXT, OnChange)
	ON_EN_SETFOCUS(IDC_DETAILTEXT,OnSetfocusDetailtext)
	//}}AFX_MSG_MAP
	ON_STN_CLICKED(IDC_E1, OnStnClickedE1)
	ON_BN_CLICKED(IDC_CHK_AUTOGENIMG, OnBnClickedChkAutogenimg)
	ON_BN_CLICKED(IDC_BTN_AUTOGENIMAGE_INFOS, OnBnClickedAutoGenImageInfo)
END_MESSAGE_MAP()


void CItemPage2::OnBildAusw() {
	UpdateData(true);
	CString test = m_dpicture;
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_dpicture);
	UpdateData(false);
	if (test != m_dpicture) {
		OnChange();
		if (m_dpicture != "")
			m_bDPictureAutoGenImg = FALSE;
	}
}

BOOL CItemPage2::OnInitDialog() 
{
	UpdateData(false);

	m_ctrlE1.ActivateTooltip("Texteditor öffnen");

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CItemPage2::EnableDialog(BOOL show) {
	if (!show) {
		GetDlgItem(IDC_PICTURE)->EnableWindow(false);
		GetDlgItem(IDC_EDITICON)->EnableWindow(false);
		GetDlgItem(IDC_BILD_AUSW)->EnableWindow(false);
		GetDlgItem(IDC_TEMPLATE)->EnableWindow(false);
		GetDlgItem(IDC_EDITVORLAGE)->EnableWindow(false);
		GetDlgItem(IDC_VORL_AUSW)->EnableWindow(false);
		GetDlgItem(IDC_DETAILTEXT)->EnableWindow(false);
	} else {
		GetDlgItem(IDC_PICTURE)->EnableWindow(true);
		GetDlgItem(IDC_EDITICON)->EnableWindow(true);
		GetDlgItem(IDC_BILD_AUSW)->EnableWindow(true);
		GetDlgItem(IDC_TEMPLATE)->EnableWindow(true);
		GetDlgItem(IDC_EDITVORLAGE)->EnableWindow(true);
		GetDlgItem(IDC_VORL_AUSW)->EnableWindow(true);
		GetDlgItem(IDC_DETAILTEXT)->EnableWindow(true);
	}

	updateAutoGenImageCtrls(show);
}

void CItemPage2::OnVorlAusw() 
{
	UpdateData(true);
	CString test = m_template;
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
	if (test != m_template) OnChange();
}

void CItemPage2::OnEditicon() 
{	CString p,a;
	UpdateData(true);
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_dpicture);
		
}


void CItemPage2::OnEditvorlage() 
{
	CString p,a,sp;
	UpdateData(true);
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemPage2::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_DETAILTEXT);
	
	ASSERT(d1);
	
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d1->MoveWindow(&pr);
}

BOOL CItemPage2::OnSetActive() 
{
	BOOL status = CPropertyPageExt::OnSetActive();
//	m_ps->m_pdoc->m_pRightView->m_pArtikelView->ResizeNow();	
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

	return status;
}

void CItemPage2::OnChange() 
{
	UpdateData();
	SetModified();
}


void CItemPage2::OnSetfocusDetailtext() {
	m_editid = IDC_DETAILTEXT;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
	// Text des Feldes in CCEditView eintragen
	m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	
}

void CItemPage2::OnStnClickedE1()
{
	UpdateData(TRUE);
	CTextEditorPopup dlg(&this->m_detailtext, m_ps->m_pdoc, "Artikel " + (CString)m_ps->GetItem()->GetIdNr()  + ": Detailbeschreibung");
	if (dlg.DoModal() == IDOK) {
		SetModified(dlg.GetModify());
		m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(m_detailtext);
		UpdateData(FALSE);
	}
}

void CItemPage2::OnBnClickedChkAutogenimg()
{
	m_bDPictureAutoGenImg = ((CButton*)GetDlgItem(IDC_CHK_AUTOGENIMG))->GetCheck();
	updateAutoGenImageCtrls();
	SetModified();
}

void CItemPage2::OnBnClickedAutoGenImageInfo() {
	m_ps->showAutoGenImageInfos(DN_DETAILBILD);
}

void CItemPage2::updateAutoGenImageCtrls(BOOL bShow) {
	if (!this->m_hWnd) return; // View noch nicht gültig

	BOOL bGeneratable = FALSE;
	CAutoGenImage* pAutoGen = CAutoGenImageUtil::getAutoGenImageByName(DN_DETAILBILD);

	if (pAutoGen) {
		if (pAutoGen->getSrc() != "") bGeneratable = TRUE;
	}

	if (bGeneratable) {
		((CButton*)GetDlgItem(IDC_CHK_AUTOGENIMG))->SetCheck(m_bDPictureAutoGenImg);
		GetDlgItem(IDC_CHK_AUTOGENIMG)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BTN_AUTOGENIMAGE_INFOS)->ShowWindow((m_bDPictureAutoGenImg ? SW_SHOW : SW_HIDE));
		GetDlgItem(IDC_PICTURE)->ShowWindow((m_bDPictureAutoGenImg ? SW_HIDE : SW_SHOW));
	} else {
		m_bDPictureAutoGenImg = FALSE;
		GetDlgItem(IDC_CHK_AUTOGENIMG)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_AUTOGENIMAGE_INFOS)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_PICTURE)->ShowWindow(TRUE);
	}
	
	GetDlgItem(IDC_PICTURE)->EnableWindow(!m_bDPictureAutoGenImg && bShow);
	GetDlgItem(IDC_EDITICON)->EnableWindow(!m_bDPictureAutoGenImg && bShow);
	GetDlgItem(IDC_BILD_AUSW)->EnableWindow(!m_bDPictureAutoGenImg && bShow);	

	GetDlgItem(IDC_CHK_AUTOGENIMG)->EnableWindow(bShow);
	GetDlgItem(IDC_BTN_AUTOGENIMAGE_INFOS)->EnableWindow(bShow);
}