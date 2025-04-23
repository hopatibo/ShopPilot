// LanguageSelectionDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "LanguageSelectionDlg.h"
#include "istooldoc.h"
#include "pilotini.h"


// CLanguageSelectionDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CLanguageSelectionDlg, CDialog)
CLanguageSelectionDlg::CLanguageSelectionDlg(CIstoolDoc *doc, int preselectedLang, CWnd* pParent)
	: CDialog(CLanguageSelectionDlg::IDD, pParent)
{
	VERIFY(doc);
	m_pDoc = doc;
	m_iLang = preselectedLang;
}

CLanguageSelectionDlg::~CLanguageSelectionDlg()
{
}

void CLanguageSelectionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_LANG, m_ctrlCombo);
}


BEGIN_MESSAGE_MAP(CLanguageSelectionDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CLanguageSelectionDlg-Meldungshandler

BOOL CLanguageSelectionDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString lname[MAXLANG+2];
	
	lname[0] = "universell";
	pISTOOLDOC->m_shop.getLanglist(&lname[1]);


	// Sprachen auslesen und in Combo einfügen
	for (int i=0; i <= MAXLANG + 1; i++) {
		int index = m_ctrlCombo.AddString(lname[i]);
		m_ctrlCombo.SetItemData(index, i-1); // fängt mit -1 uiversell an
	}

	m_ctrlCombo.SetCurSel(m_iLang + 1);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CLanguageSelectionDlg::OnBnClickedOk()
{
	int i = m_ctrlCombo.GetCurSel();
	if (i >= 0) {
		m_iLang = m_ctrlCombo.GetItemData(i);
	} else {
		ASSERT(0);
	}
	OnOK();
}