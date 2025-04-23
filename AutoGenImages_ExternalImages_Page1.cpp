// AutoGenImages_ExternalImages_Page1.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "AutoGenImages_ExternalImages_Page1.h"
#include "AutoGenImages_ExternalImages_Sheet.h"
#include "dirdialog.h"
#include "istooldoc.h"
#include "regex.h"


// CAutoGenImages_ExternalImages_Page1-Dialogfeld

IMPLEMENT_DYNAMIC(CAutoGenImages_ExternalImages_Page1, CPropertyPage)
CAutoGenImages_ExternalImages_Page1::CAutoGenImages_ExternalImages_Page1()
	: CPropertyPage(CAutoGenImages_ExternalImages_Page1::IDD)
	//, m_strSourceDir(_T("D:\\_projekt\\onlineshop-ag.ch\\upgrade_md\\os_onlineshop-ag\\bilder\\artikelgruppen\\"))
	//, m_strSourceDir(_T("D:\\screens\\"))
	, m_strSourceDir(pISTOOLDOC->m_shop.m_Catalog)
	, m_strTargetDir(_T(""))
	, m_strRegex(_T("\\.{jpe?g}|{gif}|{png}$"))
	, m_bRecursive(TRUE)
{
	m_nSelectedFilter = 0;
	m_nSelectedRecOption = 1;
	m_pSheet = NULL;
}

CAutoGenImages_ExternalImages_Page1::~CAutoGenImages_ExternalImages_Page1()
{
}

void CAutoGenImages_ExternalImages_Page1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SOURCE_DIR, m_strSourceDir);
	DDX_Text(pDX, IDC_TARGET_DIR, m_strTargetDir);
	DDX_Text(pDX, IDC_FILTER_REGEX, m_strRegex);
	DDX_Radio(pDX, IDC_SELECT_ALL, m_nSelectedFilter);
	DDX_Check(pDX, IDC_RECURSIVE, m_bRecursive);
	DDX_Radio(pDX, IDC_RECURSIVE_SINGLE_DIR, m_nSelectedRecOption);

	GetDlgItem(IDC_RECURSIVE_SINGLE_DIR)->EnableWindow(m_bRecursive);
	GetDlgItem(IDC_RECURSIVE_MULTI_DIR)->EnableWindow(m_bRecursive);
}


BEGIN_MESSAGE_MAP(CAutoGenImages_ExternalImages_Page1, CPropertyPage)
	ON_BN_CLICKED(IDC_FILTER_REGEX_PREVIEW, OnBnClickedFilterRegexPreview)
	ON_BN_CLICKED(IDC_RECURSIVE, OnBnClickedRecursive)
	ON_BN_CLICKED(IDC_SOURCE_DIR_SELECT, OnBnClickedSourceDirSelect)
	ON_BN_CLICKED(IDC_TARGET_DIR_SELECT, OnBnClickedTargetDirSelect)
END_MESSAGE_MAP()


// CAutoGenImages_ExternalImages_Page1-Meldungshandler

void CAutoGenImages_ExternalImages_Page1::OnBnClickedFilterRegexPreview()
{
	
	UpdateData();

	CString strRegex = "";
	CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_LIST_FILES);

	CStringArray images;
	
	pList->DeleteAllItems();

	if (m_nSelectedFilter == 0) {
		strRegex = "\\.{jpe?g}|{gif}|{png}$";
	} else if (m_nSelectedFilter == 1) {
		GetDlgItem(IDC_FILTER_REGEX)->GetWindowText(strRegex);
	}

	CWaitCursor w;
	FindMatchingFiles(m_strSourceDir, strRegex, m_bRecursive, images);

	CString strColTitle = "";
	strColTitle.Format("Datei (insg. %d)", images.GetCount());
	((CListCtrl*)GetDlgItem(IDC_LIST_FILES))->DeleteColumn(0);
	((CListCtrl*)GetDlgItem(IDC_LIST_FILES))->InsertColumn(0, strColTitle, LVCFMT_LEFT, 400);

	for (int i = 0; i < images.GetCount(); i++) {
		pList->InsertItem(i, images[i]);
	}	
	

	
}

void CAutoGenImages_ExternalImages_Page1::FindMatchingFiles(CString strDir, CString strRegex, BOOL bRecursive, CStringArray& arrFilesOut) {
	CRegex::FindFiles(strDir, strRegex, bRecursive, &arrFilesOut);
}

BOOL CAutoGenImages_ExternalImages_Page1::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	((CListCtrl*)GetDlgItem(IDC_LIST_FILES))->InsertColumn(0, "Datei", LVCFMT_LEFT, 400);

	//GetDlgItem(IDC_FILTER_REGEX)->SetWindowText("\\.{jpe?g}|{png}$");

	LOGFONT lf;
	CFont* pFont = GetDlgItem(IDC_FILTER_REGEX)->GetFont();
	pFont->GetLogFont(&lf);

	CFont* pNewFont = new CFont;
	strcpy_s(lf.lfFaceName, _T("Courier New"));
	pNewFont->CreateFontIndirect(&lf);
	
	GetDlgItem(IDC_FILTER_REGEX)->SetFont(pNewFont);


	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

BOOL CAutoGenImages_ExternalImages_Page1::OnSetActive()
{
	m_pSheet->SetWizardButtons(PSWIZB_NEXT);
	m_pSheet->GetDlgItem(IDCANCEL)->ShowWindow(SW_SHOW);

	return CPropertyPage::OnSetActive();
}

void CAutoGenImages_ExternalImages_Page1::OnBnClickedRecursive()
{
	UpdateData(1);
}

void CAutoGenImages_ExternalImages_Page1::OnBnClickedSourceDirSelect()
{
	UpdateData(1);

	CDirDialog dlg("Bitte wählen Sie das Verzeichnis, das die Bilder enthält:");
	if (int tmp = dlg.DoBrowse(m_strSourceDir)) {
		m_strSourceDir = dlg.m_strPath;
	}
	

	UpdateData(0);
}

void CAutoGenImages_ExternalImages_Page1::OnBnClickedTargetDirSelect()
{
	UpdateData(1);

	CDirDialog dlg("Bitte wählen Sie das Verzeichnis, in das die skalierten Bilder gespeichert werden sollen:", TRUE);
	if (int tmp = dlg.DoBrowse(m_strSourceDir)) {
		m_strTargetDir = dlg.m_strPath;
	}
	
	UpdateData(0);
}

BOOL CAutoGenImages_ExternalImages_Page1::CheckUserInput() {
	UpdateData(TRUE);

	m_strSourceDir.TrimRight('\\');
	m_strTargetDir.TrimRight('\\');

	// Source
	if (!m_strSourceDir.GetLength()) {
		AfxMessageBox("Bitte geben Sie das Quellverzeichnis an");
		return FALSE;
	} else {
		CFileFind ff;
		if (!ff.FindFile(m_strSourceDir)) {
			if (IDYES == AfxMessageBox("Verzeichnis " + m_strSourceDir + " nicht gefunden.\nSoll das Verzeichnis nun angelegt werden?", MB_YESNO)) {
				if (!CreateDirectory(m_strSourceDir, NULL)) {
					AfxMessageBox("Das Verzeichnis " + m_strSourceDir + " konnte nicht angelegt werden.");
					return FALSE;
				}
			} else {
				return FALSE;
			}
		}
	}

	// Output
	if (!m_strTargetDir.GetLength()) {
		AfxMessageBox("Bitte geben Sie das Zielverzeichnis an");
		return FALSE;
	} else {
		CFileFind ff;
		if (!ff.FindFile(m_strTargetDir)) {
			if (IDYES == AfxMessageBox("Verzeichnis " + m_strTargetDir + " nicht gefunden.\nSoll das Verzeichnis nun angelegt werden?", MB_YESNO)) {
				if (!CreateDirectory(m_strTargetDir, NULL)) {
					AfxMessageBox("Das Verzeichnis " + m_strTargetDir + " konnte nicht angelegt werden.");
					return FALSE;
				}
			} else {
				return FALSE;
			}
		}
	}

	// Input != Output?
	if (m_strSourceDir.CompareNoCase(m_strTargetDir) == 0) {
		AfxMessageBox("Quellverzeichnis und Zielverzeichnis dürfen nicht identisch sein.");
		return FALSE;
	}

	// Regex + Leer
	if (m_nSelectedFilter == 2) {
		if (!m_strRegex.GetLength()) {
			AfxMessageBox("Bitte geben Sie den regulären Ausdruck an, oder wählen Sie 'Alle Bild-Dateien'");
		}
	}

	UpdateData(FALSE);

	return TRUE;
}

LRESULT CAutoGenImages_ExternalImages_Page1::OnWizardNext()
{
	// Abbruch falls Daten nicht vollständig ok sind.
	if (!CheckUserInput()) return -1;

	return CPropertyPage::OnWizardNext();
}
