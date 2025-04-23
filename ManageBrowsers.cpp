// ManageBrowsers.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "ManageBrowsers.h"
#include ".\managebrowsers.h"
#include "pilotini.h"


// CManageBrowsers-Dialogfeld

IMPLEMENT_DYNAMIC(CManageBrowsers, CDialog)
CManageBrowsers::CManageBrowsers(CWnd* pParent /*=NULL*/)
	: CDialog(CManageBrowsers::IDD, pParent)
{
	m_nSel = -1;
}

CManageBrowsers::~CManageBrowsers()
{
	
}

void CManageBrowsers::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST, m_ctrlList);
}


BEGIN_MESSAGE_MAP(CManageBrowsers, CDialog)
	ON_BN_CLICKED(IDC_BTN_ADD, OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_DEL, OnBnClickedBtnDel)
	ON_BN_CLICKED(IDC_BTN_UP, OnBnClickedBtnUp)
	ON_BN_CLICKED(IDC_BTN_DOWN, OnBnClickedBtnDown)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST, OnLvnItemchangedList)
END_MESSAGE_MAP()


// CManageBrowsers-Meldungshandler

void CManageBrowsers::OnBnClickedBtnAdd()
{
	CFileDialog dlg(TRUE, 0, 0, OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT, "exe (*.exe)|*.exe||");
	if (dlg.DoModal() == IDOK) {
		CString file = dlg.GetPathName();
		//m_ctrlList.InsertItem(m_ctrlList.GetItemCount(), file);
		m_browsers.Add(file);
		ListBrowsers();
	}
}

void CManageBrowsers::OnBnClickedBtnDel()
{
	//AfxTrace("%i\n", m_nSel);
	m_browsers.RemoveAt(m_nSel);
	ListBrowsers();
	
	m_ctrlList.SetSelectionMark(-1);
	
	EnableButtons();
}

void CManageBrowsers::OnBnClickedBtnUp()
{
	//m_nSel--;
	CString tmp = m_browsers[m_nSel-1];
	m_browsers[m_nSel-1] = m_browsers[m_nSel];
	m_browsers[m_nSel] = tmp;
	ListBrowsers();

	m_ctrlList.SetItemState(m_nSel, ~LVIS_SELECTED, LVIS_SELECTED);
	m_ctrlList.SetItemState(m_nSel-1, LVIS_SELECTED, LVIS_SELECTED);
	m_ctrlList.SetSelectionMark(m_nSel-1);

	EnableButtons();
}

void CManageBrowsers::OnBnClickedBtnDown()
{
	//m_nSel++;
	CString tmp = m_browsers[m_nSel+1];
	m_browsers[m_nSel+1] = m_browsers[m_nSel];
	m_browsers[m_nSel] = tmp;
	ListBrowsers();

	m_ctrlList.SetItemState(m_nSel, ~LVIS_SELECTED, LVIS_SELECTED);
	m_ctrlList.SetItemState(m_nSel+1, LVIS_SELECTED, LVIS_SELECTED);
	m_ctrlList.SetSelectionMark(m_nSel+1);


	EnableButtons();
}

void CManageBrowsers::OnBnClickedOk()
{
	for (int i = 0; i < m_nMaxBrowsers; i++) {
		CString browser = "";
		if (i < m_browsers.GetCount()) browser = m_browsers[i];
		CString name = "";
		name.Format("browser%d", i);
		Cpilotini::WriteSPilotProfileString("browsers", name, browser);
	}
	OnOK();
}

BOOL CManageBrowsers::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rect;
	m_ctrlList.GetWindowRect(&rect);

	m_ctrlList.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_ctrlList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_FLATSB);

	m_ctrlList.InsertColumn(0, "Browser", LVCFMT_LEFT, rect.Width()-40-4/*Border*/);
	m_ctrlList.InsertColumn(1, "", LVCFMT_LEFT, 40);

	for (int i = 0; i < m_nMaxBrowsers; i++) {
		CString name = "";
		name.Format("browser%d", i);
		CString x = Cpilotini::GetSPilotProfileString("browsers", name, "");
		if (x != "") {
			m_browsers.Add(x);
		}
	}

	ListBrowsers();

	return TRUE;
}

void CManageBrowsers::ListBrowsers() {
	m_ctrlList.DeleteAllItems();

	int nIndex = 0;
    
	for (int i = 0; i < m_browsers.GetCount(); i++) {
		CString x = m_browsers[i];
		if (x != "") {
			m_ctrlList.InsertItem(i, x);
		}
	}

	if (m_browsers.GetCount() > 0) {
		m_ctrlList.SetItemText(0, 1, "(std)");
	}
}

void CManageBrowsers::OnLvnItemchangedList(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	//m_nSel = -1;

	if (pNMLV->uNewState == 3) m_nSel = pNMLV->iItem;
	m_ctrlList.SetSelectionMark(m_nSel);

	EnableButtons();

	*pResult = 0;
}

void CManageBrowsers::EnableButtons() {
	BOOL bAdd = FALSE;
	BOOL bDel = FALSE;
	BOOL bUp = FALSE;
	BOOL bDown = FALSE;

	m_nSel = m_ctrlList.GetSelectionMark();
	//AfxTrace("selected item: %i\n", m_nSel);

	if (m_nSel >= 0) {
		bDel = TRUE;
	}

	if (m_ctrlList.GetItemCount() < m_nMaxBrowsers) {
		bAdd = TRUE;
	}

	GetDlgItem(IDC_BTN_ADD)->EnableWindow(bAdd);
	GetDlgItem(IDC_BTN_DEL)->EnableWindow(bDel);


	if (m_nSel > 0) {
		bUp = TRUE;
	}

	if ((m_nSel >= 0) && (m_nSel < (m_ctrlList.GetItemCount() - 1))) {
		bDown = TRUE;
	}

	GetDlgItem(IDC_BTN_UP)->EnableWindow(bUp);
	GetDlgItem(IDC_BTN_DOWN)->EnableWindow(bDown);
}
