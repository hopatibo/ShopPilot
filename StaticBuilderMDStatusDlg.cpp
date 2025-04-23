// StaticBuilderMDStatusDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "htmlview.h"
#include "StaticBuilderMDStatusDlg.h"
#include ".\staticbuildermdstatusdlg.h"


// CStaticBuilderMDStatusDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CStaticBuilderMDStatusDlg, CDialog)
CStaticBuilderMDStatusDlg::CStaticBuilderMDStatusDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStaticBuilderMDStatusDlg::IDD, pParent)
{
	//VERIFY(images.Create(IDB_SBMD_STATUS, 16, 16, RGB(54,0,0)));
	CBitmap bmp;
	bmp.LoadBitmap(IDB_SBMD_STATUS);
	images.Create(16, 16, ILC_COLOR16|ILC_MASK, 1, 1);
	images.Add(&bmp, RGB(255,255,255));
}

CStaticBuilderMDStatusDlg::~CStaticBuilderMDStatusDlg()
{
}

void CStaticBuilderMDStatusDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_URLS, m_ctrlUrls);
}


BEGIN_MESSAGE_MAP(CStaticBuilderMDStatusDlg, CDialog)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CStaticBuilderMDStatusDlg-Meldungshandler
void CStaticBuilderMDStatusDlg::setUrls(CStringList &urls) {
	m_ctrlUrls.DeleteAllItems();
	POSITION pos = urls.GetHeadPosition();
	int index = 0;
	while (pos) {
		CString url = urls.GetAt(pos);
		index = m_ctrlUrls.InsertItem(index, url, 0);
		
		index++;
		urls.GetNext(pos);
	}
}

void CStaticBuilderMDStatusDlg::setUrlActive(CString url) {
	if (!IsWindowVisible()) return;
	for (int i = 0; i < m_ctrlUrls.GetItemCount(); i++) {
		CString cur = m_ctrlUrls.GetItemText(i, 0);
		if (url.Find(cur) > -1) {
			m_ctrlUrls.DeleteItem(i);
			m_ctrlUrls.InsertItem(i, cur, 1);
			break;
		}
	}	
}

void CStaticBuilderMDStatusDlg::setUrlDone(CString url) {
	if (!IsWindowVisible()) return;
	for (int i = 0; i < m_ctrlUrls.GetItemCount(); i++) {
		CString cur = m_ctrlUrls.GetItemText(i, 0);
		if (url.Find(cur) > -1) {
			m_ctrlUrls.DeleteItem(i);
			m_ctrlUrls.InsertItem(i, cur, 2);
			break;
		}
	}	
}

void CStaticBuilderMDStatusDlg::show(CWnd* pParent) {
	ShowWindow(SW_SHOW);
	CRect prect;
	pParent->GetWindowRect(&prect);
	CRect rect;
	GetWindowRect(&rect);
	MoveWindow(prect.right - rect.Width(), prect.top, rect.Width(), rect.Height());
}

void CStaticBuilderMDStatusDlg::hide() {
	ShowWindow(SW_HIDE);
}

BOOL CStaticBuilderMDStatusDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_ctrlUrls.SetImageList(&images, LVSIL_SMALL);
	//m_ctrlUrls.InsertColumn(0, "URL", LVCFMT_LEFT, 300);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CStaticBuilderMDStatusDlg::OnClose()
{
	if (pISTOOLDOC->m_pHTMLView->stack_getcount()) {
		int res = AfxMessageBox("Möchten Sie auch die Erzeugung der Händlershops abbrechen?", MB_YESNOCANCEL);
		if (res == IDCANCEL) return;
		if (res == IDYES) pISTOOLDOC->m_pHTMLView->stack_reset();
	}

	CDialog::OnClose();
}
