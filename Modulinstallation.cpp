// Modulinstallation.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "Modulinstallation.h"
#include "istooldoc.h"
#include "modulutil.h"
#include "util.h"

// CModulinstallation-Dialogfeld

//IMPLEMENT_DYNAMIC(CModulinstallation, CDialog)
CModulinstallation::CModulinstallation(CIstoolDoc* pdoc, CWnd* pParent /*=NULL*/)
	: CResizeDialog(CModulinstallation::IDD, pParent)
{
	VERIFY(pdoc);
	m_pdoc = pdoc;
	m_pselInfo = NULL;
}

CModulinstallation::~CModulinstallation()
{
}

void CModulinstallation::DoDataExchange(CDataExchange* pDX)
{
	CResizeDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_MODULE, m_list);
	DDX_Control(pDX, IDC_MODUL_INFO_BOX, m_infoBox);
}


BEGIN_MESSAGE_MAP(CModulinstallation, CResizeDialog)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_MODULE, OnLvnItemchangedListModule)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CModulinstallation-Meldungshandler
BOOL CModulinstallation::OnInitDialog()
{
	CResizeDialog::OnInitDialog();

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition
	
	SetResize(IDC_STATIC, 0,0,0,0);
	SetResize(IDC_LIST_MODULE, SZ_RESIZE(1));
	SetResize(IDC_STATIC2, 0,1,0,1);
	SetResize(IDC_MODUL_INFO_BOX,0,1,1,1);
	SetResize(IDOK, SZ_REPOS(1));
	SetResize(IDCANCEL, SZ_REPOS(1));

	CRect rect;
	m_list.GetWindowRect(&rect);
	m_list.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);

	m_list.InsertColumn(0, "Modul", LVCFMT_LEFT, 300);
	m_list.InsertColumn(1, "Version", LVCFMT_LEFT, 50);
	m_list.InsertColumn(2, "Reservierte Seiten", LVCFMT_LEFT, rect.Width() - 50 - 300 - 4);

	m_infoBox.SetOptions(ECOOP_OR, ECO_AUTOVSCROLL | ECO_AUTOHSCROLL);
	//m_infoBox.SetBackgroundColor(FALSE, RGB(214,211,206));

	// Module die im PROGDIR\ep-modules liegen anzeigen
	PrintModules();

	CUtil::WindowPosRestore(this, "modulinstallation");
	
	return TRUE;  
}

void CModulinstallation::OnLvnItemchangedListModule(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	index = pNMLV->iItem;
	if ((index >= 0) && (pNMLV->uNewState != 0)) {
		CModulInfo* pinfo = m_infoList.GetAt((POSITION) m_list.GetItemData(index));
		m_infoBox.SetSel(0, -1);
		m_infoBox.ReplaceSel(pinfo->beschreibung);
		m_pselInfo = pinfo;
	} else {
		m_infoBox.SetSel(0, -1);
		m_infoBox.ReplaceSel("");
		m_pselInfo = NULL;
	}
	*pResult = 0;
}

#include "util.h"
#include ".\modulinstallation.h"
void CModulinstallation::PrintModules(void)
{
	m_list.DeleteAllItems();

	CModulUtil::GetAvailableModules(&m_infoList);

	POSITION pos = m_infoList.GetHeadPosition();
	while (pos)
	{
		CModulInfo* pinfo = m_infoList.GetAt(pos);
		int i = m_list.GetItemCount();
		m_list.InsertItem(i, pinfo->name);
		m_list.SetItemText(i, 1, pinfo->version);
		m_list.SetItemText(i, 2, pinfo->seiten);
		m_list.SetItemData(i, (DWORD) pos);
		m_infoList.GetNext(pos);
	}
}
void CModulinstallation::OnClose()
{
	CUtil::WindowPosStore(this, "modulinstallation");
	CResizeDialog::OnClose();
}

void CModulinstallation::OnOK()
{
	CUtil::WindowPosStore(this, "modulinstallation");
	CResizeDialog::OnOK();
}

void CModulinstallation::OnCancel()
{
	CUtil::WindowPosStore(this, "modulinstallation");
	CResizeDialog::OnCancel();
}
