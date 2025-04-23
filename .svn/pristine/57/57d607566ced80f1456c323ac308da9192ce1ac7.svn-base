#include "stdafx.h"
#include "ItemPage1.h"
#include "FileDialogs.h"
#include "Istool.h"
#include "ItemSheet.h"
#include "catobj.h"
#include "IstoolDoc.h"
#include "IstoolRightView.h"
#include "ArtikelOptionenView.h"
#include "HTMLEditor/crtview.h"
#include <process.h>
#include "util.h"
#include "pilotini.h"
#include ".\itempage1.h"
#include "autogenimage.h"


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_DYNCREATE(CItemPage1, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CItemPage1
CItemPage1::CItemPage1() : CPropertyPageExt(CItemPage1::IDD)
{
	//{{AFX_DATA_INIT(CItemPage1)
	//}}AFX_DATA_INIT
	m_editid = IDC_DESCRIPTION;
	SetModified(FALSE);
	m_bmpActive.LoadBitmap(IDB_STIFT);
	m_bmpInactive.LoadBitmap(IDB_STIFT_INACTIVE);
	m_bPictureAutoGenImg = FALSE;
}

CItemPage1::~CItemPage1()
{
}


void CItemPage1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItemPageOld1)
	DDX_Control(pDX, IDC_STEUERSATZ, m_steuersatz);
	DDX_Text(pDX, IDC_DESCRIPTION, m_description);
	DDX_ArtikelID(pDX, IDC_IDNR, m_idnr);
	DDV_MaxChars(pDX, m_idnr, 40);	

	DDX_Text(pDX, IDC_PICTURE, m_picture);
	DDX_Preisangabe(pDX, IDC_PRICE, m_price);

	DDX_Text(pDX, IDC_DESCRIPTION2, m_ergaenz1);
	DDX_Text(pDX, IDC_DESCRIPTION3, m_ergaenz2);
	DDX_Control(pDX, IDC_E1, m_ctrlE1);
	DDX_Control(pDX, IDC_E2, m_ctrlE2);
	DDX_Control(pDX, IDC_E3, m_ctrlE3);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItemPage1, CPropertyPage)
	//{{AFX_MSG_MAP(CItemPage1)
	ON_BN_CLICKED(IDC_BILD_AUSW, OnBildAusw)
	ON_BN_CLICKED(IDC_EDITBILD, OnEditbild)
	ON_EN_CHANGE(IDC_IDNR, OnChange)
	ON_EN_SETFOCUS(IDC_DESCRIPTION, OnSetfocusDescription)
	ON_EN_SETFOCUS(IDC_DESCRIPTION2, OnSetfocusDescription2)
	ON_EN_SETFOCUS(IDC_DESCRIPTION3, OnSetfocusDescription3)
	ON_CBN_EDITUPDATE(IDC_STEUERSATZ, OnChange)
	ON_EN_CHANGE(IDC_PRICE, OnChange)
	ON_EN_CHANGE(IDC_PICTURE, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION2, OnChange)
	ON_EN_CHANGE(IDC_DESCRIPTION3, OnChange)
	//}}AFX_MSG_MAP
	ON_CBN_SELENDOK(IDC_STEUERSATZ, OnCbnSelendokSteuersatz)
	ON_STN_CLICKED(IDC_E1, OnStnClickedE1)
	ON_STN_CLICKED(IDC_E2, OnStnClickedE2)
	ON_STN_CLICKED(IDC_E3, OnStnClickedE3)
	ON_BN_CLICKED(IDC_CHK_AUTOGENIMG, OnBnClickedChkAutogenimg)
	ON_BN_CLICKED(IDC_BTN_AUTOGENIMAGE_INFOS, OnBnClickedAutoGenImageInfo)
END_MESSAGE_MAP()




void CItemPage1::OnBildAusw() {
	UpdateData(true);
	CString temp = m_picture;
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_picture);
	UpdateData(FALSE);
	if (temp != m_picture) {
		OnChange();
		if (m_picture != "")
			m_bPictureAutoGenImg = FALSE;
	}
	showPreviewImage();
}

void CItemPage1::OnEditbild() 
{
	CString p,a;
	UpdateData(true);
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_picture);
	showPreviewImage();
}


BOOL CItemPage1::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();


	BuilSteuersatzCombo();
	CWnd* d1 = GetDlgItem(IDC_DESCRIPTION);
	CWnd* d2 = GetDlgItem(IDC_DESCRIPTION2);
	CWnd* d3 = GetDlgItem(IDC_DESCRIPTION3);
	d1->RedrawWindow();
	d2->RedrawWindow();
	d3->RedrawWindow();

	m_ctrlE1.ActivateTooltip("Texteditor öffnen");
	m_ctrlE2.ActivateTooltip("Texteditor öffnen");
	m_ctrlE3.ActivateTooltip("Texteditor öffnen");

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

/////////////////////////////////////////////////////////////////////////////
//	Felder (de)aktivieren
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		show			Aktivieren wenn true, sonst deaktivieren
/////////////////////////////////////////////////////////////////////////////
void CItemPage1::EnableDialog(BOOL show) {
	if (!show) {
        GetDlgItem(IDC_IDNR)->EnableWindow(false);
		GetDlgItem(IDC_PRICE)->EnableWindow(false);
		GetDlgItem(IDC_STEUERSATZ)->EnableWindow(false);
		GetDlgItem(IDC_PICTURE)->EnableWindow(false);
		GetDlgItem(IDC_EDITBILD)->EnableWindow(false);
		GetDlgItem(IDC_BILD_AUSW)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION2)->EnableWindow(false);
		GetDlgItem(IDC_DESCRIPTION3)->EnableWindow(false);
	} 	else  {
        GetDlgItem(IDC_IDNR)->EnableWindow(true);
		GetDlgItem(IDC_PRICE)->EnableWindow(true);
		GetDlgItem(IDC_STEUERSATZ)->EnableWindow(true);
		GetDlgItem(IDC_PICTURE)->EnableWindow(true);
		GetDlgItem(IDC_EDITBILD)->EnableWindow(true);
		GetDlgItem(IDC_BILD_AUSW)->EnableWindow(true);
		GetDlgItem(IDC_DESCRIPTION)->EnableWindow(true);
		GetDlgItem(IDC_DESCRIPTION2)->EnableWindow(true);
		GetDlgItem(IDC_DESCRIPTION3)->EnableWindow(true);
	}
	CWnd* pwnd = GetDlgItem(IDC_STEUERSATZ);
	if (pwnd != NULL) ((CComboBox*)pwnd)->SetCurSel(selectedSteuersatz);

	updateAutoGenImageCtrls(show);
}


/////////////////////////////////////////////////////////////////////////////
//	Ctrls in der Breite anpassen
/////////////////////////////////////////////////////////////////////////////
// Parameter:
//		width			Breite des Fensters!
/////////////////////////////////////////////////////////////////////////////
void CItemPage1::ResizeCtrls(int width,int height)
{
	CWnd* d1 = GetDlgItem(IDC_DESCRIPTION);
	CWnd* d2 = GetDlgItem(IDC_DESCRIPTION2);
	CWnd* d3 = GetDlgItem(IDC_DESCRIPTION3);
	ASSERT(d1 && d2 && d3);
	
	CRect pr;
	d1->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d1->MoveWindow(&pr);

	d2->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d2->MoveWindow(&pr);

	d3->GetWindowRect(&pr);
	ScreenToClient(&pr);
	pr = CRect(pr.left, pr.top, pr.left + width - 30, pr.bottom);
	d3->MoveWindow(&pr);
}

BOOL CItemPage1::OnSetActive() 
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

	GetDlgItem(IDC_KURZBESCHREIBUNG)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_BESCHR)
	);

	GetDlgItem(IDC_ERGAENZUNG1)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ1)
	);
	GetDlgItem(IDC_ERGAENZUNG2)->SetWindowText(
		Cpilotini::GetProjectProfileString("aliases",DN_ERGAENZ2)
	);

	((CStatic*)GetDlgItem(IDC_E3))->SetCursor(::LoadCursor(NULL, IDC_APPSTARTING));
	((CStatic*)GetDlgItem(IDC_ERGAENZUNG2))->SetCursor(::LoadCursor(NULL, IDC_APPSTARTING));

	return status;
}

void CItemPage1::OnChange() 
{
	UpdateData();
	SetModified();
	showPreviewImage();
}

void CItemPage1::OnSetfocusDescription() 
{
	m_editid = IDC_DESCRIPTION;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
	((CStatic*)GetDlgItem(IDC_E1))->SetBitmap(HBITMAP(m_bmpActive));
	((CStatic*)GetDlgItem(IDC_E2))->SetBitmap(HBITMAP(m_bmpInactive));
	((CStatic*)GetDlgItem(IDC_E3))->SetBitmap(HBITMAP(m_bmpInactive));
	if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) { m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt);	}
}

void CItemPage1::OnSetfocusDescription2() 
{
	m_editid = IDC_DESCRIPTION2;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    ((CStatic*)GetDlgItem(IDC_E2))->SetBitmap(HBITMAP(m_bmpActive));
	((CStatic*)GetDlgItem(IDC_E1))->SetBitmap(HBITMAP(m_bmpInactive));
	((CStatic*)GetDlgItem(IDC_E3))->SetBitmap(HBITMAP(m_bmpInactive));
	// Text des Feldes in CCEditView eintragen
	if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) { m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt); }
}

void CItemPage1::OnSetfocusDescription3() 
{
	m_editid = IDC_DESCRIPTION3;	
	m_ps->m_pdoc->m_pRightView->m_pEditView->m_setback = false;
	CString txt;
	GetDlgItem(m_editid)->GetWindowText(txt);
    ((CStatic*)GetDlgItem(IDC_E3))->SetBitmap(HBITMAP(m_bmpActive));
	((CStatic*)GetDlgItem(IDC_E1))->SetBitmap(HBITMAP(m_bmpInactive));
	((CStatic*)GetDlgItem(IDC_E2))->SetBitmap(HBITMAP(m_bmpInactive));
	// Text des Feldes in CCEditView eintragen
	if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) { m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(txt); }
}

void CItemPage1::BuilSteuersatzCombo() {
	CString str;
	int index;

	m_steuersatz.ResetContent();

	str.Format("%4.1f%%",m_ps->m_pdoc->m_shop.GetSteuersatzWert(0));
	index = m_steuersatz.AddString(str);

	str.Format("%4.1f%%",m_ps->m_pdoc->m_shop.GetSteuersatzWert(1));
	index = m_steuersatz.AddString(str);

	str.Format("%4.1f%%",m_ps->m_pdoc->m_shop.GetSteuersatzWert(2));
	index = m_steuersatz.AddString(str);
}
void CItemPage1::OnCbnSelendokSteuersatz()
{
	selectedSteuersatz = ((CComboBox*)GetDlgItem(IDC_STEUERSATZ))->GetCurSel();
	SetModified();
	UpdateData(true);
}

#include "texteditorpopup.h"
void CItemPage1::OnStnClickedE1()
{
	UpdateData(TRUE);
	CTextEditorPopup dlg(&this->m_description, m_pdoc, "Artikel " + m_idnr  + ": Beschreibung");
	if (dlg.DoModal() == IDOK) {
		SetModified(dlg.GetModify());
		if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) { m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(m_description); }
		UpdateData(FALSE);
	}
}

void CItemPage1::OnStnClickedE2()
{
	UpdateData(TRUE);
	CTextEditorPopup dlg(&this->m_ergaenz1, m_pdoc, "Artikel " + m_idnr  + ": Ergänzung 1");
	if (dlg.DoModal() == IDOK) {
		SetModified(dlg.GetModify());
		if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) { m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(m_ergaenz1); }
		UpdateData(FALSE);
	}
}

void CItemPage1::OnStnClickedE3()
{
	UpdateData(TRUE);
	CTextEditorPopup dlg(&this->m_ergaenz2, m_ps->m_pdoc, "Artikel " + m_idnr  + ": Ergänzung 2");
	if (dlg.DoModal() == IDOK) {
		SetModified(dlg.GetModify());
		if (m_ps->m_pdoc->m_pRightView->m_pEditView->m_pSite) { m_ps->m_pdoc->m_pRightView->m_pEditView->SetSource(m_ergaenz2); }
		UpdateData(FALSE);
	}
}

void CItemPage1::OnBnClickedChkAutogenimg()
{
	m_bPictureAutoGenImg = ((CButton*)GetDlgItem(IDC_CHK_AUTOGENIMG))->GetCheck();
	updateAutoGenImageCtrls();
	SetModified();
}

void CItemPage1::OnBnClickedAutoGenImageInfo() {
	m_ps->showAutoGenImageInfos(DN_BILD);
}

void CItemPage1::updateAutoGenImageCtrls(BOOL bShow) {
	BOOL bGeneratable = FALSE;
	CAutoGenImage* pAutoGen = CAutoGenImageUtil::getAutoGenImageByName(DN_BILD);

	if (pAutoGen) {
		if (pAutoGen->getSrc() != "") bGeneratable = TRUE;
	}

	if (bGeneratable) {
		((CButton*)GetDlgItem(IDC_CHK_AUTOGENIMG))->SetCheck(m_bPictureAutoGenImg);
		GetDlgItem(IDC_CHK_AUTOGENIMG)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_BTN_AUTOGENIMAGE_INFOS)->ShowWindow((m_bPictureAutoGenImg ? SW_SHOW : SW_HIDE));
		GetDlgItem(IDC_PICTURE)->ShowWindow((m_bPictureAutoGenImg ? SW_HIDE : SW_SHOW));
	} else {
		m_bPictureAutoGenImg = FALSE;
		GetDlgItem(IDC_CHK_AUTOGENIMG)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_BTN_AUTOGENIMAGE_INFOS)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_PICTURE)->ShowWindow(TRUE);
	}
	
	GetDlgItem(IDC_PICTURE)->EnableWindow(!m_bPictureAutoGenImg && bShow);
	GetDlgItem(IDC_EDITBILD)->EnableWindow(!m_bPictureAutoGenImg && bShow);
	GetDlgItem(IDC_BILD_AUSW)->EnableWindow(!m_bPictureAutoGenImg && bShow);	

	GetDlgItem(IDC_CHK_AUTOGENIMG)->EnableWindow(bShow);
	GetDlgItem(IDC_BTN_AUTOGENIMAGE_INFOS)->EnableWindow(bShow);
}

void CItemPage1::showPreviewImage() {
	CWnd* pWnd = GetDlgItem(IDC_PREVIEW_IMAGE);

	if (m_picture.GetLength() > 1) {

		/*HBITMAP startBitmap = (HBITMAP)LoadImage(NULL, "d:\\test_alt.bmp", IMAGE_BITMAP,0,0, LR_LOADFROMFILE);
		if (!startBitmap)
		{
			return;
		}*/

		bool bErr = false;

		if (CUtil::FileExists(m_VorlagenVerz + "\\" + m_picture)) {
			m_cxiPreviewImage.Load(m_VorlagenVerz + "\\" + m_picture);
		} else {
			bErr = true;
		}

		if (!bErr) {
			if (!m_cxiPreviewImage.IsValid()){
				CString s = m_cxiPreviewImage.GetLastError();
				bErr = true;
			}
		}

		if (bErr) {
			//AfxMessageBox(s);
			pWnd->ShowWindow(SW_HIDE);
			return;
		}


		{
			// Bestimmung der Zieldimensionen
			DWORD inwidth = m_cxiPreviewImage.GetWidth();
			DWORD inheight = m_cxiPreviewImage.GetHeight();
			int nWidth = 120;
			int nHeight = 120;

			if (inwidth > nWidth || inheight > nHeight) {
				double factor = (double)inheight / (double)inwidth;

				if (nWidth && nHeight) {
					//TRACE("*** (%d x %d) -> ", inwidth, inheight);
					// Einpassen in eine Box mit den angegebenen Dimensionen
					int diffWidth = nWidth - inwidth;
					int diffHeight = nHeight - inheight;
					if (diffWidth < diffHeight) {
						// Höhe anpassen
						nHeight = (int)((double)nWidth * factor);
					} else {
						// Breite anpassen
						nWidth = (int)((double)nHeight / factor);
					}
					//TRACE("(%d x %d)\n", nWidth, nHeight);
				} else if (!nWidth && nHeight) {
					nWidth = (int)ceil((double)nHeight / factor);
				} else if (nWidth && !nHeight) {
					nHeight = (int)ceil((double)nWidth * factor);
				} else if (!nWidth && !nHeight) {
					nWidth = inwidth;
					nHeight = inheight;
				}

				m_cxiPreviewImage.Resample(nWidth, nHeight, nsCxImage::CxImage::InterpolationMethod::IM_BICUBIC2, 0);
			}
		}
		
		HBITMAP bitmap = m_cxiPreviewImage.MakeBitmap();//- > MakeBitmap (m_ctrlStaticImage1.GetDC () - > m_hDC);
		((CStatic*)pWnd)->SetBitmap(bitmap);
		pWnd->ShowWindow(SW_SHOW);
	} else {
		pWnd->ShowWindow(SW_HIDE);
	}
	
	
}