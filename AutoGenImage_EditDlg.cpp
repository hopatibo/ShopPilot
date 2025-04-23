// AutoScaleImage_EditDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "AutoGenImage_EditDlg.h"
#include "autogenimage.h"
#include "istooldoc.h"
#include "util.h"
#include "utilimage.h"
#include "webbrowser.h"

// CAutoScaleImage_EditDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CAutoGenImage_EditDlg, CDialog)
CAutoGenImage_EditDlg::CAutoGenImage_EditDlg(CAutoGenImage* pData, CAutoGenImageList *pAutoGenImagesWork, CIstoolDoc *pDoc, CWnd* pParent /*=NULL*/)
	: CDialog(CAutoGenImage_EditDlg::IDD, pParent)
	, m_nWidth(0)
	, m_nHeight(0)
	, m_bOverwriteAll(FALSE)
	, m_strBrandingFile(_T(""))
	, m_bBrandingEnabled(FALSE)
	, m_strFilePrefix(_T(""))
	, m_strFilePostfix(_T(""))
	, m_nBrandingTransparency(0)
	, m_strImageDir(_T(""))
	, m_strPreviewFile(_T(""))
	, m_bAskForMissingFiles(FALSE)
{
	m_pData = pData;
	m_pListAutoGenImagesWork = pAutoGenImagesWork;
	m_pdoc = pDoc;
	wb2 = NULL;
}

CAutoGenImage_EditDlg::~CAutoGenImage_EditDlg()
{
	if (wb2) { delete wb2; wb2 = NULL; }
}

void CAutoGenImage_EditDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_SRC, m_comboSrcs);
	DDX_Text(pDX, IDC_EDIT_WIDTH, m_nWidth);
	DDV_MinMaxUInt(pDX, m_nWidth, 0, 9999);
	DDX_Text(pDX, IDC_EDIT_HEIGHT, m_nHeight);
	DDV_MinMaxUInt(pDX, m_nHeight, 0, 9999);
	DDX_Check(pDX, IDC_CHK_OVERWRITE, m_bOverwriteAll);
	DDX_Control(pDX, IDC_SLIDER_BRANDING_TRANSPARENCY, m_ctrlBrandingTransparency);
	DDX_Text(pDX, IDC_EDIT_BRANDING_FILE, m_strBrandingFile);
	DDX_Check(pDX, IDC_CHK_BRANDING, m_bBrandingEnabled);
	DDX_Text(pDX, IDC_EDIT_PRE, m_strFilePrefix);
	DDX_Text(pDX, IDC_EDIT_POST, m_strFilePostfix);
	DDX_Text(pDX, IDC_EDIT_BRANDING_TRANSPARENCY, m_nBrandingTransparency);
	DDV_MinMaxInt(pDX, m_nBrandingTransparency, 0, 100);
	DDX_Text(pDX, IDC_EDIT_DIR, m_strImageDir);
	DDX_Control(pDX, IDC_COMBO_BRANDING_POSITION, m_ctrlBrandingPosition);
	DDX_Text(pDX, IDC_EDIT_PREVIEW_FILE, m_strPreviewSrc);
	DDX_Control(pDX, IDC_COMBO_FILETYPE_OUT, m_ctrlFileTypeOut);
	DDX_Check(pDX, IDC_CHK_ASKFORMISSINGFILES, m_bAskForMissingFiles);
	DDX_Control(pDX, IDC_COMBO_SCALETYPE, m_ctrlScaleType);
}


BEGIN_MESSAGE_MAP(CAutoGenImage_EditDlg, CDialog)
	ON_CBN_SELCHANGE(IDC_COMBO_SRC, OnCbnSelchangeComboSrc)
	ON_BN_CLICKED(IDC_BTN_SEARCH_DIR, OnBnClickedBtnSearchDir)
	ON_BN_CLICKED(IDC_BTN_SEARCH_BRANDING_FILE, OnBnClickedBtnSearchBrandingFile)
	ON_BN_CLICKED(IDC_CHK_BRANDING, OnBnClickedChkBranding)
	ON_NOTIFY(NM_RELEASEDCAPTURE, IDC_SLIDER_BRANDING_TRANSPARENCY, OnNMReleasedcaptureSliderBrandingTransparency)
	ON_EN_CHANGE(IDC_EDIT_BRANDING_TRANSPARENCY, OnEnChangeEditBrandingTransparency)
	ON_BN_CLICKED(IDC_BTN_PREVIEW, OnBnClickedBtnPreview)
	ON_BN_CLICKED(IDC_BTN_SEARCH_PREVIEW, OnBnClickedBtnSearchPreview)
	ON_CBN_SELCHANGE(IDC_COMBO_SCALETYPE, OnCbnSelchangeComboScaletype)
	ON_BN_CLICKED(IDC_BTN_CHOOSE_BG_COLOR, OnBnClickedBtnChooseBgColor)
END_MESSAGE_MAP()


// CAutoScaleImage_EditDlg-Meldungshandler

BOOL CAutoGenImage_EditDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_ctrlBrandingTransparency.SetRange(0,100, TRUE);
	m_ctrlBrandingTransparency.SetTicFreq(10);
	m_ctrlBrandingTransparency.SetPos(m_pData->getBrandingTransparency());

	GetDlgItem(IDC_EDIT_FIELD)->SetWindowText(m_pData->getField());
	m_nWidth = m_pData->getWidth();
	m_nHeight = m_pData->getHeight();
	m_bOverwriteAll = m_pData->getOverwriteAll();
	m_nBgColor = m_pData->getFillUpColor();
	
	m_comboSrcs.AddString("(nicht autom. erzeugen)");
	m_comboSrcs.AddString("(Verzeichnis)");
	CStringList options;
	BOOL bIsSource = FALSE;
	POSITION pos = m_pListAutoGenImagesWork->GetHeadPosition();
	while (pos) {
		CAutoGenImage* p = m_pListAutoGenImagesWork->GetAt(pos);
		if (p->getSrc() == m_pData->getField()) {
			bIsSource = TRUE;
		}
		if ((p->getField() != m_pData->getField()) && (p->getSrc() == "")) {
			options.AddTail(p->getField());
		}
		m_pListAutoGenImagesWork->GetNext(pos);
	}

	if (!bIsSource) {
		POSITION pos = options.GetHeadPosition();
		while (pos) {
			m_comboSrcs.AddString(options.GetAt(pos));
			options.GetNext(pos);
		}
	} else {
		AfxMessageBox("Dieses Feld dient bereits als Quelle für ein anderes Feld.\nAus diesem Grund können Sie dieses Bild nicht automatisch erzeugen lassen.");
		OnCancel();
	}
	
	CString src = m_pData->getSrc();
	if (src != "") {
		m_comboSrcs.SelectString(0, m_pData->getSrc());
	} else {// Nicht skalieren
		m_comboSrcs.SetCurSel(0);
	}

	m_strFilePrefix = m_pData->getImageDirPrefix();
	m_strFilePostfix = m_pData->getImageDirPostfix();
	m_strImageDir = m_pData->getImageDir();

	m_strBrandingFile = m_pData->getBrandingFile();
	m_bBrandingEnabled = (m_pData->getBrandingFile().GetLength() > 0);
	m_nBrandingTransparency = m_pData->getBrandingTransparency();

	// Positionierung des Brandings
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::topleft, "oben links");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::topcenter, "oben zentriert");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::topright, "oben rechts");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::middleleft, "zentriert links");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::middlecenter, "zentriert");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::middleright, "zentriert rechts");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::bottomleft, "unten links");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::bottomcenter, "unten zentriert");
	m_ctrlBrandingPosition.InsertString(CUtilImage::Position::bottomright, "unten rechts");
	m_ctrlBrandingPosition.SetCurSel(m_pData->getBrandingPosition());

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
	if (m_pData->getFileTypeOut() != "") m_ctrlFileTypeOut.SelectString(0, m_pData->getFileTypeOut());
	else m_ctrlFileTypeOut.SetCurSel(0);

	m_bAskForMissingFiles = m_pData->getAskForMissingFiles();

	m_strPreviewFile = "";
	m_strPreviewSrc = "";
	
	UpdateData(0);

	if (this->m_nWidth && this->m_nHeight && (this->m_nBgColor > -1)) {
		this->m_ctrlScaleType.SetCurSel(1);
		this->changeScaleType(1);
	} else if (this->m_nWidth && this->m_nHeight) {
		this->m_ctrlScaleType.SetCurSel(2);
		this->changeScaleType(2);
	} else if (this->m_nWidth) {
		this->m_ctrlScaleType.SetCurSel(3);
		this->changeScaleType(3);
	} else if (this->m_nHeight) {
		this->m_ctrlScaleType.SetCurSel(4);
		this->changeScaleType(4);
	} else {
		this->m_ctrlScaleType.SetCurSel(0);
		this->changeScaleType(0);
	}

	enableEditFields();

	showPreview();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CAutoGenImage_EditDlg::showPreview () {
	UpdateData();

	CString url = "about:blank";
	CString filesize = "";

	if (m_strPreviewFile != "") {
		url = m_strPreviewFile;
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

void CAutoGenImage_EditDlg::enableEditFields() {
	UpdateData();

	BOOL bEnableScale = TRUE;
	BOOL bEnableImageDir = TRUE;
	
	switch (m_comboSrcs.GetCurSel()) {
	case 0:		bEnableScale = FALSE;
				bEnableImageDir = FALSE;
				m_bBrandingEnabled = FALSE;
				break;
	case 1:		bEnableScale = TRUE;
				bEnableImageDir = TRUE;
				break;
	default:	bEnableScale = TRUE;
				bEnableImageDir = FALSE;
				break;
	}

	BOOL bEnableBranding = m_bBrandingEnabled;
	
	GetDlgItem(IDC_CHK_OVERWRITE)->EnableWindow(bEnableScale);
	GetDlgItem(IDC_CHK_ASKFORMISSINGFILES)->EnableWindow(bEnableImageDir);
	GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(bEnableScale);
	GetDlgItem(IDC_EDIT_HEIGHT)->EnableWindow(bEnableScale);
	GetDlgItem(IDC_COMBO_FILETYPE_OUT)->EnableWindow(bEnableScale);

	GetDlgItem(IDC_EDIT_DIR)->EnableWindow(bEnableImageDir);
	GetDlgItem(IDC_BTN_SEARCH_DIR)->EnableWindow(bEnableImageDir);
	GetDlgItem(IDC_EDIT_POST)->EnableWindow(bEnableImageDir);
	GetDlgItem(IDC_EDIT_PRE)->EnableWindow(bEnableImageDir);

	GetDlgItem(IDC_CHK_BRANDING)->EnableWindow(bEnableScale);
	GetDlgItem(IDC_EDIT_BRANDING_FILE)->EnableWindow(bEnableBranding);
	GetDlgItem(IDC_BTN_SEARCH_BRANDING_FILE)->EnableWindow(bEnableBranding);
	GetDlgItem(IDC_COMBO_BRANDING_POSITION)->EnableWindow(bEnableScale);
	GetDlgItem(IDC_SLIDER_BRANDING_TRANSPARENCY)->EnableWindow(bEnableBranding);
	GetDlgItem(IDC_EDIT_BRANDING_TRANSPARENCY)->EnableWindow(bEnableBranding);

	GetDlgItem(IDC_BTN_PREVIEW)->EnableWindow(m_strPreviewSrc.GetLength());

	UpdateData(0);
}

void CAutoGenImage_EditDlg::OnOK()
{
	UpdateData();

	// Daten übernehmen
	CString strSrc = "";
	CString strFileTypeOut = "";
	int sel = m_comboSrcs.GetCurSel();
	if (sel > 0) 
		m_comboSrcs.GetLBText(sel, strSrc);
	
	sel = m_ctrlFileTypeOut.GetCurSel();
	if (sel > 0)
		m_ctrlFileTypeOut.GetLBText(sel, strFileTypeOut);


	m_pData->setWidth(m_nWidth);
	m_pData->setHeight(m_nHeight);
	m_pData->setSrc(strSrc);
	m_pData->setOverwriteAll(m_bOverwriteAll);
	m_pData->setAskForMissingFiles(m_bAskForMissingFiles);
	m_pData->setFileTypeOut(strFileTypeOut);

	if (m_bBrandingEnabled) {
		m_pData->setBrandingFile(m_strBrandingFile);
	} else {
		m_pData->setBrandingFile("");
	}
	m_pData->setBrandingTransparency(m_nBrandingTransparency);
	m_pData->setBrandingPosition((CUtilImage::Position)m_ctrlBrandingPosition.GetCurSel());

	m_pData->setImageDir(m_strImageDir);
	m_pData->setImageDirPrefix(m_strFilePrefix);
	m_pData->setImageDirPostfix(m_strFilePostfix);

	m_pData->setFillUpColor(m_nBgColor);
	
	CDialog::OnOK();
}

void CAutoGenImage_EditDlg::OnCbnSelchangeComboSrc()
{
	enableEditFields();
}

#include "dirdialog.h"
void CAutoGenImage_EditDlg::OnBnClickedBtnSearchDir()
{
	// Quellenverzeichnis auswählen
	UpdateData();
	CDirDialog dlg("Bitte wählen Sie das Verzeichnis, das die Bilder enthält:");
	dlg.m_strInitDir = m_pdoc->m_shop.m_Catalog;
	if (int tmp = dlg.DoBrowse()) {
		CString dir = dlg.m_strPath;
		CString chkDir = dir;
		CString chkCat = m_pdoc->m_shop.m_Catalog;
		if (chkDir.MakeLower().Find(chkCat.MakeLower()) == 0) {
			dir.Delete(0, m_pdoc->m_shop.m_Catalog.GetLength()+1);
			m_strImageDir = dir;
			UpdateData(0);
		}
	}
}

#include "filedialogs.h"
#include ".\autogenimage_editdlg.h"
void CAutoGenImage_EditDlg::OnBnClickedBtnSearchBrandingFile()
{
	// Brandingdatei auswählen
	UpdateData();
	CString temp = m_strBrandingFile;
	CFileDialogs fd;
	fd.DoDlgImg(m_pdoc->m_shop.m_Catalog,&m_strBrandingFile);
	UpdateData(FALSE);
}

void CAutoGenImage_EditDlg::OnBnClickedChkBranding()
{
	enableEditFields();
}

void CAutoGenImage_EditDlg::OnNMReleasedcaptureSliderBrandingTransparency(NMHDR *pNMHDR, LRESULT *pResult)
{
	UpdateData();
	m_nBrandingTransparency = m_ctrlBrandingTransparency.GetPos();
	UpdateData(0);
	*pResult = 0;
}

void CAutoGenImage_EditDlg::OnEnChangeEditBrandingTransparency()
{
	// TODO:  Falls dies ein RICHEDIT-Steuerelement ist, wird das Kontrollelement
	// diese Benachrichtigung nicht senden, es sei denn, Sie setzen den CDialog::OnInitDialog() außer Kraft.
	// Funktion und Aufruf CRichEditCtrl().SetEventMask()
	// mit dem ENM_CHANGE-Flag ORed in der Eingabe.

	UpdateData();
	m_ctrlBrandingTransparency.SetPos(m_nBrandingTransparency);
	UpdateData(0);
}

void CAutoGenImage_EditDlg::OnBnClickedBtnPreview()
{
	// Vorschaubild erzeugen und anzeigen
	UpdateData();
	if (m_strPreviewSrc.GetLength()) {
		CWaitCursor w;
		m_strPreviewFile = "";
		CString fileIn = m_pdoc->m_shop.m_Catalog + "\\" + m_strPreviewSrc;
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
			if (m_bBrandingEnabled && m_strBrandingFile.GetLength()) {
				fileBranding = m_pdoc->m_shop.m_Catalog + "\\" + m_strBrandingFile;
			}

			// Ausgabedatei erzeugen
			CString fileOut = CUtil::GetSystemTempDir() + "\\imagepreview." + fileExt;
			CStringList errors;
			CUtilImage::ScaleResult status = CUtilImage::copyResized(
				fileIn, 
				fileOut, 
				m_nWidth, 
				m_nHeight, 
				m_pdoc, 
				&errors, 
				fileBranding, 
				m_nBrandingTransparency, 
				(CUtilImage::Position)m_ctrlBrandingPosition.GetCurSel(),
				m_nBgColor
			);
			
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
				m_strPreviewFile = fileOut;
			}
		}	
	}
	UpdateData(FALSE);
	showPreview();
}

void CAutoGenImage_EditDlg::OnBnClickedBtnSearchPreview()
{
	// Vorschaudatei auswählen
	UpdateData();
	CString temp = m_strPreviewSrc;
	
	CFileDialogs fd;
	fd.DoDlgImg(m_pdoc->m_shop.m_Catalog, &temp);
	
	if (temp != "") {
		m_strPreviewSrc = temp;
		m_strPreviewFile = "";
	}
	UpdateData(FALSE);
	enableEditFields();
}

void CAutoGenImage_EditDlg::OnCbnSelchangeComboScaletype()
{
	UpdateData();
	int nSelected = this->m_ctrlScaleType.GetCurSel();
	this->changeScaleType(nSelected);
}

void CAutoGenImage_EditDlg::changeScaleType(int nTo) {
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

void CAutoGenImage_EditDlg::OnBnClickedBtnChooseBgColor()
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
