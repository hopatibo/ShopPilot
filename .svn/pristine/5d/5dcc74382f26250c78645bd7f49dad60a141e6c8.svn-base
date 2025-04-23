// SubCatSetDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SubCatSetDlg.h"
#include ".\subcatsetdlg.h"
#include "Shop.h"
#include "mylists.h"


// CSubCatSetDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CSubCatSetDlg, CDialog)
CSubCatSetDlg::CSubCatSetDlg(CArray <int,int> *subcatset, CSubCatalogList *subcatlist,
							 CWnd* pParent /*=NULL*/)
	: CDialog(CSubCatSetDlg::IDD, pParent)
{
	psubcatset = subcatset;
	psubcatlist = subcatlist;
}

CSubCatSetDlg::~CSubCatSetDlg()
{
}

void CSubCatSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST, m_checklist);
}


BEGIN_MESSAGE_MAP(CSubCatSetDlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_AUF, OnBnClickedAuf)
	ON_BN_CLICKED(IDC_AB, OnBnClickedAb)
	ON_LBN_SELCHANGE(IDC_LIST, OnLbnSelchangeList)
END_MESSAGE_MAP()


// CSubCatSetDlg-Meldungshandler

BOOL CSubCatSetDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	int i = 0;
	int cnt = psubcatlist->GetCount();
	CArray <int,int> fullset;
	// zuerst markierte einfügen
	for (i = 0; i < psubcatset->GetCount(); i++) {
		int val = psubcatset->GetAt(i);
		CSubCatalog *s = Find(val);
		if (s) {
			CString nr;
			nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
			int iPos = m_checklist.AddString(nr);
			m_checklist.SetItemData(iPos, s->subcatid);
 			m_checklist.SetCheck(iPos, 1);
		}
	}
    // restliche einfügen
	POSITION p = psubcatlist->GetHeadPosition();
	while (p) {
		CSubCatalog *s = psubcatlist->GetAt(p);
		// prüfen ob schon eingetragen
		BOOL found = false;
		for (i = 0; i < m_checklist.GetCount(); i++) {
			if (m_checklist.GetItemData(i) == s->subcatid)
			   found = true;
		}
		if (!found) {
			CString nr;
			nr.Format("%2d - %s (%s)",s->subcatid,s->name,s->langname);
			int iPos = m_checklist.AddString(nr);
			m_checklist.SetItemData(iPos, s->subcatid);
		}
		psubcatlist->GetNext(p);
	}
	GetDlgItem(IDC_AUF)->EnableWindow(FALSE);
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}
CSubCatalog* CSubCatSetDlg::Find(int id)
{
	POSITION p = psubcatlist->GetHeadPosition();
	while (p) {
		CSubCatalog *s = psubcatlist->GetAt(p);
		if (s->subcatid == id) return s;
		psubcatlist->GetNext(p);
	}
	return NULL;
}



void CSubCatSetDlg::InsertIntoArray(int val) {
	for (int i = 0; i <= psubcatset->GetCount(); i++) {
		if (i == psubcatset->GetCount()) {
			psubcatset->Add(val);
			break;
		}
		if (psubcatset->GetAt(i) == val) { // doppelte
			TRACE("ERROR (CSubCatSetDlg::InsertIntoArray): v1=%d v2=%d\n", val, psubcatset->GetAt(i));
			break;
		}
//		if (psubcatset->GetAt(i) > val) {
//			psubcatset->InsertAt(i, val);
//			break;
//		}
	}
}

void CSubCatSetDlg::OnBnClickedOk()
{
	int i=0;
	psubcatset->RemoveAll();
	for (i = 0; i < m_checklist.GetCount(); i++) {
		if (m_checklist.GetCheck(i)) {
			int val = m_checklist.GetItemData(i);
			InsertIntoArray(val);
		}
	}
	OnOK();
}

void CSubCatSetDlg::OnBnClickedAuf()
{
	int index = m_checklist.GetCurSel();
	if (index > 0) {
		CString str;
		m_checklist.GetText( index, str.GetBuffer(512) );
		CString strabove;
		m_checklist.GetText( index - 1, strabove.GetBuffer(512) );
		int subc = m_checklist.GetItemData(index);   
		int subcabove = m_checklist.GetItemData(index - 1);
		int checked = m_checklist.GetCheck(index);
		int checkedabove = m_checklist.GetCheck(index -1);

		m_checklist.DeleteString(index - 1);
		m_checklist.DeleteString(index - 1);

		m_checklist.InsertString( index -1, str);
		m_checklist.InsertString( index , strabove);
		m_checklist.SetItemData( index -1 , subc);
		m_checklist.SetItemData( index , subcabove);
		m_checklist.SetCheck(index,checked);
		m_checklist.SetCheck(index -1,checkedabove);
	}
}

void CSubCatSetDlg::OnBnClickedAb()
{
	int index = m_checklist.GetCurSel();
	if (index <  m_checklist.GetCount() - 1 ) {
		CString str;
		m_checklist.GetText( index, str.GetBuffer(512) );
		CString strunder;
		m_checklist.GetText( index + 1, strunder.GetBuffer(512) );
		int subc = m_checklist.GetItemData(index);   
		int subcunder = m_checklist.GetItemData(index + 1);
		int checked = m_checklist.GetCheck(index);
		int checkedunder = m_checklist.GetCheck(index + 1);

		m_checklist.DeleteString(index + 1);
		m_checklist.DeleteString(index + 1);

		m_checklist.InsertString( index + 1, str);
		m_checklist.InsertString( index , strunder);
		m_checklist.SetItemData( index + 1 , subc);
		m_checklist.SetItemData( index , subcunder);
		m_checklist.SetCheck(index,checked);
		m_checklist.SetCheck(index + 1,checkedunder);
	}
}

void CSubCatSetDlg::OnLbnSelchangeList()
{
	if (m_checklist.GetCurSel() >= 0) {
		GetDlgItem(IDC_AUF)->EnableWindow();
	} else {
		GetDlgItem(IDC_AUF)->EnableWindow(FALSE);
	}

}
