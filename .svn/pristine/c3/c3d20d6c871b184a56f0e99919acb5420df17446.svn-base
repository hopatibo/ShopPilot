// AutoGenImages_ExternalImages_Page2.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "autogenimages_externalimages_page1.h"
#include "autogenimages_externalimages_page2.h"
#include "AutoGenImages_ExternalImages_Sheet.h"
#include "istooldoc.h"
#include "webbrowser.h"

#include "autogenimage.h"
#include "util.h"
#include "utilimage.h"


// CAutoGenImages_ExternalImages_Page2-Dialogfeld

IMPLEMENT_DYNAMIC(CAutoGenImages_ExternalImages_Page2, CPropertyPage)
CAutoGenImages_ExternalImages_Page2::CAutoGenImages_ExternalImages_Page2()
	: CPropertyPage(CAutoGenImages_ExternalImages_Page2::IDD)
, m_nWidth(0)
, m_nHeight(0)
, m_bBranding(FALSE)
, m_strBrandingFile(_T(""))
, m_nBrandingTransparency(0)
, m_strBrandingPosition(_T(""))
, m_strOutputFormat(_T(""))
, m_strPreviewImageSrc(_T(""))
{
	m_pSheet = NULL;
	m_strPreviewImage = "";
	wb2 = NULL;
}

CAutoGenImages_ExternalImages_Page2::~CAutoGenImages_ExternalImages_Page2()
{
	if (wb2) { delete wb2; wb2 = NULL; }
}

void CAutoGenImages_ExternalImages_Page2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);

	DDX_Text(pDX, IDC_EDIT_WIDTH, m_nWidth);
	DDX_Text(pDX, IDC_EDIT_HEIGHT, m_nHeight);
	DDX_Check(pDX, IDC_CHK_BRANDING, m_bBranding);
	DDX_Text(pDX, IDC_EDIT_BRANDING_FILE, m_strBrandingFile);
	DDX_Slider(pDX, IDC_SLIDER_BRANDING_TRANSPARENCY, m_nBrandingTransparency);
	DDX_CBString(pDX, IDC_COMBO_BRANDING_POSITION, m_strBrandingPosition);
	DDX_CBString(pDX, IDC_COMBO_FILETYPE_OUT, m_strOutputFormat);
	DDX_Text(pDX, IDC_EDIT_PREVIEW_FILE, m_strPreviewImageSrc);

	GetDlgItem(IDC_EDIT_BRANDING_FILE)->EnableWindow(m_bBranding);
	GetDlgItem(IDC_BTN_SEARCH_BRANDING_FILE)->EnableWindow(m_bBranding);
	GetDlgItem(IDC_SLIDER_BRANDING_TRANSPARENCY)->EnableWindow(m_bBranding);
	GetDlgItem(IDC_EDIT_BRANDING_TRANSPARENCY)->EnableWindow(m_bBranding);
	GetDlgItem(IDC_COMBO_BRANDING_POSITION)->EnableWindow(m_bBranding);
	DDX_Control(pDX, IDC_SLIDER_BRANDING_TRANSPARENCY, m_ctrlBrandingTransparency);
	DDX_Control(pDX, IDC_COMBO_BRANDING_POSITION, m_ctrlBrandingPosition);
	DDX_Control(pDX, IDC_COMBO_FILETYPE_OUT, m_ctrlFileTypeOut);
	DDX_Control(pDX, IDC_COMBO_SCALETYPE, m_ctrlScaleType);
}


BEGIN_MESSAGE_MAP(CAutoGenImages_ExternalImages_Page2, CPropertyPage)
	ON_BN_CLICKED(IDC_BTN_SEARCH_BRANDING_FILE, OnBnClickedBtnSearchBrandingFile)
	ON_BN_CLICKED(IDC_BTN_SEARCH_PREVIEW, OnBnClickedBtnSearchPreview)
	ON_BN_CLICKED(IDC_BTN_PREVIEW, OnBnClickedBtnPreview)
	ON_BN_CLICKED(IDC_CHK_BRANDING, OnBnClickedChkBranding)
	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER_BRANDING_TRANSPARENCY, OnNMReleasedcaptureSliderBrandingTransparency)
	ON_CBN_SELCHANGE(IDC_COMBO_SCALETYPE, OnCbnSelchangeComboScaletype)
	ON_BN_CLICKED(IDC_BTN_CHOOSE_BG_COLOR, OnBnClickedBtnChooseBgColor)
END_MESSAGE_MAP()

//#include "FileDialogs.h"
#include "FilePreviewDialog.h"
#include ".\autogenimages_externalimages_page2.h"
void CAutoGenImages_ExternalImages_Page2::OnBnClickedBtnSearchBrandingFile()
{
	// Brandingdatei auswählen
	UpdateData();
	CString temp = m_strBrandingFile;
	
	char *filter ="Alle Bilder (*.gif;*.jpg;*.jepg;*.png) |*.gif; *.jpg; *.jepg; *.png|compuserve Bitmap (*.gif)|*.gif|JEPG Bilddatei (*.jpg;*.jepg)|*.jpg; *.jepg|Portable Network Graphic (*.png)|*.png|Alle Dateien (*.*)|*.*||";
	CFilePreviewDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir = pISTOOLDOC->m_shop.m_Catalog;

	if (m_strBrandingFile != "") {
		inidir = m_strBrandingFile;
		int nPos = inidir.ReverseFind('\\');
		inidir = inidir.Left(nPos);
	}
	
	fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	fd.initalfile = m_strBrandingFile;
	fd.m_pOFN->lpstrTitle = "Branding-Bild wählen";

	if (fd.DoModal() == IDOK) {
		m_strBrandingFile = fd.GetPathName();
		UpdateData(FALSE);	
	}
}

void CAutoGenImages_ExternalImages_Page2::OnBnClickedBtnSearchPreview()
{
	// Brandingdatei auswählen
	UpdateData();
	CString temp = m_strPreviewImageSrc;
	//fd.DoDlgImg(m_pSheet->m_pPage1->m_strSourceDir,&m_strBrandingFile);

	char *filter ="Alle Bilder (*.gif;*.jpg;*.jepg;*.png) |*.gif; *.jpg; *.jepg; *.png|compuserve Bitmap (*.gif)|*.gif|JEPG Bilddatei (*.jpg;*.jepg)|*.jpg; *.jepg|Portable Network Graphic (*.png)|*.png|Alle Dateien (*.*)|*.*||";
	CFilePreviewDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir = pISTOOLDOC->m_shop.m_Catalog;

	if (m_strPreviewImageSrc != "") {
		inidir = m_strPreviewImageSrc;
		int nPos = inidir.ReverseFind('\\');
		inidir = inidir.Left(nPos);
	}
	
	fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	fd.initalfile = m_strPreviewImageSrc;
	fd.m_pOFN->lpstrTitle = "Vorschau-Bild wählen";

	if (fd.DoModal() == IDOK) {
		m_strPreviewImageSrc = fd.GetPathName();
		UpdateData(FALSE);	
	}
}

void CAutoGenImages_ExternalImages_Page2::OnBnClickedBtnPreview()
{
	// Vorschaubild erzeugen und anzeigen
	UpdateData();
	if (m_strPreviewImageSrc.GetLength()) {
		CWaitCursor w;
		m_strPreviewImage = "";
		CString fileIn = m_strPreviewImageSrc;
		int index = fileIn.ReverseFind('.');
		if (index > -1) {
			CString fileExt = fileIn.Right(fileIn.GetLength() - index - 1);

			// Ausgabeformat erzwingen?
			int sel = m_ctrlFileTypeOut.GetCurSel();
			if (sel > 0) {
				m_ctrlFileTypeOut.GetLBText(sel, fileExt);
			}

			// Branding
			CString fileBranding = "";
			if (m_bBranding && m_strBrandingFile.GetLength()) {
				fileBranding = m_strBrandingFile;
			}

			// Ausgabedatei erzeugen
			CString fileOut = CUtil::GetSystemTempDir() + "\\imagepreview." + fileExt;
			CStringList errors;
			CUtilImage::ScaleResult status = CUtilImage::copyResized(fileIn, fileOut, m_nWidth, m_nHeight, pISTOOLDOC, &errors, fileBranding, m_nBrandingTransparency, (CUtilImage::Position)m_ctrlBrandingPosition.GetCurSel(), m_nBgColor);
			
			// Evtl. aufgetretene Fehler ausgeben
			if (errors.GetCount()) {
				CString msg = "Es traten Fehler bei der Erzeugung des Vorschaubildes auf.";
				POSITION pos = errors.GetHeadPosition();
				while (pos) {
					msg += "\n- " + errors.GetAt(pos);
					errors.GetNext(pos);
				}
				if (status == CUtilImage::ScaleResult::resError) {
					msg += "\n\nDas Bild konnte nicht erzeugt werden.";
				}
				AfxMessageBox(msg);
			}

			if (status != CUtilImage::ScaleResult::resError) {
				m_strPreviewImage = fileOut;
			}
		}	
	}
	UpdateData(FALSE);
	showPreview();
}

void CAutoGenImages_ExternalImages_Page2::OnBnClickedChkBranding()
{
	UpdateData();
}

BOOL CAutoGenImages_ExternalImages_Page2::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	m_ctrlBrandingTransparency.SetRange(0,100, TRUE);
	m_ctrlBrandingTransparency.SetTicFreq(10);
	m_ctrlBrandingTransparency.SetPos(50);
	GetDlgItem(IDC_EDIT_BRANDING_TRANSPARENCY)->SetWindowText("50");

	// Positionierung des Brandings
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::topleft, "oben links");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::topcenter, "oben zentriert");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::topright, "oben rechts");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::middleleft, "zentriert links");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::middlecenter, "zentriert mitte");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::middleright, "zentriert rechts");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::bottomleft, "unten links");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::bottomcenter, "unten zentriert");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::bottomright, "unten rechts");
	m_ctrlBrandingPosition.SetCurSel(0);
	{
		CRect r;
		GetDlgItem(IDC_STATIC_PREVIEW)->GetWindowRect(r);
		wb2 = new CWebBrowser;
		ScreenToClient(&r);
		r.bottom -= 50;
		r.top += 50;
		r.left += 20;
		r.right -= 20;
		BOOL ret = wb2->Create(NULL, "IE_Control", WS_CHILD|WS_VISIBLE , r, this, IDC_EXPLORER);
	}

	// Ausgabeformat
	m_ctrlFileTypeOut.InsertString(0, "(Original beibehalten)");
	m_ctrlFileTypeOut.InsertString(1, "jpg");
	m_ctrlFileTypeOut.InsertString(2, "png");
	m_ctrlFileTypeOut.InsertString(3, "gif");
	m_ctrlFileTypeOut.SetCurSel(0);

	m_strPreviewImage = "";
	m_strPreviewImageSrc = "";

	showPreview();
	
	UpdateData(0);


	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CAutoGenImages_ExternalImages_Page2::showPreview () {
	UpdateData();

	CString url = "about:blank";
	CString filesize = "";

	if (m_strPreviewImage != "") {
		url = m_strPreviewImage;
		CFileStatus status;
		if( CFile::GetStatus( url, status ) )   // static function
		{   // test if directory
			if (status.m_attribute & 0x10) {
				url = "about:blank";
			} else {
				filesize.Format("(%0.1f KB)", status.m_size / 1024.);
			}
		} else {
			url = "about:blank";
		}
	}

	long flags=
		navNoHistory       |
		navNoReadFromCache |
		navNoWriteToCache  ;

	// Vorschau anzeigen
	wb2->Navigate( url, COleVariant(flags), NULL, NULL, NULL);
	// Dateigrösse ausgeben
	GetDlgItem(IDC_STATIC_PREVIEW_FILESIZE)->SetWindowText(filesize);
}

void CAutoGenImages_ExternalImages_Page2::OnNMReleasedcaptureSliderBrandingTransparency(NMHDR *pNMHDR, LRESULT *pResult)
{
	CSliderCtrl* pSlider = (CSliderCtrl*)GetDlgItem(IDC_SLIDER_BRANDING_TRANSPARENCY);
	if (pNMHDR->hwndFrom == pSlider->m_hWnd) {
		int pos = pSlider->GetPos();
		CString strPos = "";
		strPos.Format("%d", pos);
		GetDlgItem(IDC_EDIT_BRANDING_TRANSPARENCY)->SetWindowText(strPos);
	}

	*pResult = 0;
}

BOOL CAutoGenImages_ExternalImages_Page2::OnSetActive()
{
	m_pSheet->SetWizardButtons(PSWIZB_BACK | PSWIZB_NEXT);
	m_pSheet->GetDlgItem(IDCANCEL)->ShowWindow(SW_SHOW);

	return CPropertyPage::OnSetActive();
}

BOOL CAutoGenImages_ExternalImages_Page2::CheckUserInput() {
	UpdateData(TRUE);

	if ((m_nWidth < 0) || (m_nHeight < 0)) {
		AfxMessageBox("Höhe und Breite müssen grösser oder gleich 0 sein");
		return FALSE;
	}

	if (m_bBranding) {
		CFileFind ff;
		if (!ff.FindFile(m_strBrandingFile)) {
			AfxMessageBox("Das Branding-Bild existiert nicht");
			return FALSE;
		}
	}

	UpdateData(FALSE);

	return TRUE;
}

LRESULT CAutoGenImages_ExternalImages_Page2::OnWizardNext()
{
	// Abbruch falls Daten nicht vollständig ok sind.
	if (!CheckUserInput()) return -1;

	return CPropertyPage::OnWizardNext();
}

void CAutoGenImages_ExternalImages_Page2::OnCbnSelchangeComboScaletype()
{
	UpdateData();
	int nSelected = this->m_ctrlScaleType.GetCurSel();
	this->changeScaleType(nSelected);
}

void CAutoGenImages_ExternalImages_Page2::changeScaleType(int nTo) {
	UpdateData();
	CWnd* pWndWidth = GetDlgItem(IDC_EDIT_WIDTH);
	CWnd* pWndHeight = GetDlgItem(IDC_EDIT_HEIGHT);
	CWnd* pWndBgColor = GetDlgItem(IDC_EDIT_BG_COLOR);
	CWnd* pBtnChooseBgColor = GetDlgItem(IDC_BTN_CHOOSE_BG_COLOR);
	CWnd* pWndScaleInfo = GetDlgItem(IDC_EDIT_SCALE_INFO);

	switch (nTo) {
	// Nicht skalieren
	case 0: {
				pWndWidth->EnableWindow(FALSE);
				pWndHeight->EnableWindow(FALSE);
				pWndBgColor->EnableWindow(FALSE);
				pBtnChooseBgColor->EnableWindow(FALSE);
				pWndScaleInfo->SetWindowText(_T("Das Bild wird nicht skaliert."));
				m_nBgColor = -1;
				break;
			}
	// Auf Breite und Höhe skalieren (Rander werden aufgefüllt)
	case 1: {
				pWndWidth->EnableWindow(TRUE);
				pWndHeight->EnableWindow(TRUE);
				pWndBgColor->EnableWindow(TRUE);
				pBtnChooseBgColor->EnableWindow(TRUE);
				pWndScaleInfo->SetWindowText(_T("\
Das Bild wird in ein Rechteck mit\r\n\
den angegebenen Dimensionen\r\n\
eingepasst.\r\n\
Evtl. entstehende Ränder werden\r\n\
mit der Hintergrundfarbe aufgefüllt."));
				
				break;
			}
	// In Rechteck einpassen
	case 2: {
				pWndWidth->EnableWindow(TRUE);
				pWndHeight->EnableWindow(TRUE);
				pWndBgColor->EnableWindow(FALSE);
				pBtnChooseBgColor->EnableWindow(FALSE);
				m_nBgColor = -1;
				pWndScaleInfo->SetWindowText(_T("\
Das Bild wird in ein Rechteck mit\r\n\
den angegebenen Dimensionen\r\n\
eingepasst.\r\n\
Hierbei können Ränder entstehen\r\n\
falls die Seitenverhältnisse\r\n\
nicht identisch sind."));
				break;
			}
	// Auf Breite skalieren
	case 3: {
				pWndWidth->EnableWindow(TRUE);
				pWndHeight->EnableWindow(FALSE);
				pWndBgColor->EnableWindow(FALSE);
				pBtnChooseBgColor->EnableWindow(FALSE);
				pWndScaleInfo->SetWindowText(_T("Das Bild wird auf eine\r\nfeste Breite skaliert"));
				m_nBgColor = -1;
				break;
			}
	// Auf Höhe skalieren
	case 4: {
				pWndWidth->EnableWindow(FALSE);
				pWndHeight->EnableWindow(TRUE);
				pWndBgColor->EnableWindow(FALSE);
				pBtnChooseBgColor->EnableWindow(FALSE);
				pWndScaleInfo->SetWindowText(_T("Das Bild wird auf eine\r\nfeste Höhe skaliert"));
				m_nBgColor = -1;
				break;
			}
	}
	if (m_nBgColor == -1) {
		GetDlgItem(IDC_EDIT_BG_COLOR)->SetWindowText("-");
	} else {
		GetDlgItem(IDC_EDIT_BG_COLOR)->SetWindowText(CUtilImage::cr2HexCode(m_nBgColor));
	}
	UpdateData(0);
}

void CAutoGenImages_ExternalImages_Page2::OnBnClickedBtnChooseBgColor()
{
	UpdateData();

	COLORREF crInit = RGB(0xFF, 0xFF, 0xFF);
	if (this->m_nBgColor > -1) {
		crInit = this->m_nBgColor;
	}
	CColorDialog dlg(crInit, CC_FULLOPEN); 

	if (dlg.DoModal() == IDOK) {
		COLORREF crRes = dlg.GetColor();
		this->m_nBgColor = (int)crRes;
		GetDlgItem(IDC_EDIT_BG_COLOR)->SetWindowText(CUtilImage::cr2HexCode(m_nBgColor));
	}
	UpdateData(FALSE);
}

