// StaticBuilderPage2.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "util.h"
#include ".\staticbuilderpage0.h"
#include ".\staticbuildersheet.h"
#include "StaticBuilderPage2.h"


// CStaticBuilderPage2-Dialogfeld

IMPLEMENT_DYNAMIC(CStaticBuilderPage2, CPropertyPage)
CStaticBuilderPage2::CStaticBuilderPage2()
	: CPropertyPage(CStaticBuilderPage2::IDD)
	, m_seiten_nr(0)
	, m_autoindex2(false)
	, m_index_folder("")
	, m_nodetailpages(false)
	, m_bLinkStartPage2HTMLRoot(FALSE)
	, m_unique_detail(FALSE)
	, m_bmaxDetail(FALSE)
{
}

CStaticBuilderPage2::~CStaticBuilderPage2()
{
}

void CStaticBuilderPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SEITEN_NR, m_seiten_nr);
	DDV_MinMaxLong(pDX, m_seiten_nr, 0, 1400000000);
	DDX_Check(pDX, IDC_AUTOINDEX2, m_autoindex2);
	DDX_Check(pDX, IDC_CHK_NODETAILPAGES, m_nodetailpages);
	DDX_Text(pDX, IDC_VERZEICHNIS_I, m_index_folder);
	//DDV_MinChars(pDX, m_index_folder, 1);
	DDX_Check(pDX, IDC_CHECK_LINKSTARTPAGE2HTMLROOT, m_bLinkStartPage2HTMLRoot);
	DDX_Check(pDX, IDC_UNIQUE_DETAIL, m_unique_detail);
	DDX_Check(pDX, IDC_CHK_MAXDETAIL, m_bmaxDetail);
	DDX_Control(pDX, IDC_DELETE_TIME, m_delete_time_combo);
}


BEGIN_MESSAGE_MAP(CStaticBuilderPage2, CPropertyPage)
//	ON_NOTIFY(BCN_HOTITEMCHANGE, IDC_SPLIT_LINKLIST, OnBnHotItemChangeSplitLinklist)
//ON_NOTIFY(BCN_HOTITEMCHANGE, IDC_SPLIT_LINKLIST, OnBnHotItemChangeSplitLinklist)
ON_BN_CLICKED(IDC_CHK_NODETAILPAGES, OnBnClickedChkNodetailpages)
END_MESSAGE_MAP()

BOOL CStaticBuilderPage2::OnKillActive()
{
	CString test;
	int check = ((CButton*)GetDlgItem(IDC_AUTOINDEX2))->GetCheck();
	GetDlgItem(IDC_VERZEICHNIS_I)->GetWindowText(test);
	if (check && test.IsEmpty()) {
		AfxMessageBox("Es muss ein Verzeichnis angegeben werden!");
		return 0;
	}
	
	return CPropertyPage::OnKillActive();
}

BOOL CStaticBuilderPage2::OnSetActive()
{
	CStaticBuilderSheet* pparent = (CStaticBuilderSheet*) GetParent();
	BOOL m_url_rewrite = pparent->m_page0.m_url_rewrite;
	if (m_url_rewrite) {
//		CWnd* pwnd = GetDlgItem(IDC_SPLIT_LINKLIST);
//		pwnd->EnableWindow(false);
	}
	else {



	}

	return CPropertyPage::OnSetActive();
}

BOOL CStaticBuilderPage2::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	int nIndex = m_delete_time_combo.InsertString(-1,"nie löschen");
	m_delete_time_combo.SetItemData(nIndex,0);

	nIndex = m_delete_time_combo.InsertString(-1,"2 Tagen");
	m_delete_time_combo.SetItemData(nIndex,24*3600*2);

	nIndex = m_delete_time_combo.InsertString(-1,"2 Wochen");
	m_delete_time_combo.SetItemData(nIndex,24*3600*14);

	nIndex = m_delete_time_combo.InsertString(-1,"2 Monaten");
	m_delete_time_combo.SetItemData(nIndex,24*3600*30*2);

	nIndex = m_delete_time_combo.InsertString(-1,"6 Monaten");
	m_delete_time_combo.SetItemData(nIndex,24*3600*30*6);

	nIndex = m_delete_time_combo.InsertString(-1,"1 Jahr");
	m_delete_time_combo.SetItemData(nIndex,24*3600*365);

	nIndex = m_delete_time_combo.InsertString(-1,"2 Jahren");
	m_delete_time_combo.SetItemData(nIndex,24*3600*365*2);

	bool bSelected = false;
	for (int i = 0; i < m_delete_time_combo.GetCount(); i++) {
		int itime = m_delete_time_combo.GetItemData(i);
		if (itime == m_delete_time) {
			m_delete_time_combo.SetCurSel(i);
			bSelected = TRUE;
		}
	}
	// falls nichts passt
	if (!bSelected) m_delete_time_combo.SetCurSel(0);

	if (CUtil::IsStaticBuilderMDRegistered()) {
		CWnd* pwnd = GetDlgItem(IDC_STATIC_INFOINDEX);
		CString txt = "";
		pwnd->GetWindowText(txt);
		txt += "\nHinweis: Es wird immer die index.html des Standard-Händlers verwendet.";
		pwnd->SetWindowText(txt);
	}
	if (m_nodetailpages == TRUE) {
		(CWnd*)GetDlgItem(IDC_UNIQUE_DETAIL)->EnableWindow(false);
		(CWnd*)GetDlgItem(IDC_CHK_MAXDETAIL)->EnableWindow(false);
	} else {
		(CWnd*)GetDlgItem(IDC_UNIQUE_DETAIL)->EnableWindow(true);
		(CWnd*)GetDlgItem(IDC_CHK_MAXDETAIL)->EnableWindow(true);
	}


	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}


void CStaticBuilderPage2::OnBnClickedChkNodetailpages()
{
	UpdateData(true);
	if (m_nodetailpages == TRUE) {
		(CWnd*)GetDlgItem(IDC_UNIQUE_DETAIL)->EnableWindow(false);
		(CWnd*)GetDlgItem(IDC_CHK_MAXDETAIL)->EnableWindow(false);	
		m_bmaxDetail = FALSE;
		m_unique_detail = FALSE;

	} else {
		(CWnd*)GetDlgItem(IDC_UNIQUE_DETAIL)->EnableWindow(true);
		(CWnd*)GetDlgItem(IDC_CHK_MAXDETAIL)->EnableWindow(true);
	}
	UpdateData(false);
}


void CStaticBuilderPage2::OnOK()
{
	int iSel =  m_delete_time_combo.GetCurSel();
	m_delete_time =  m_delete_time_combo.GetItemData(iSel);

	CPropertyPage::OnOK();
}

