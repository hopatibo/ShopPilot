// SPAdminView.cpp : Implementierung der Klasse CSPAdminView
//

#include "stdafx.h"
#include "SPAdmin.h"

#include "SPAdminDoc.h"
#include "SPAdminView.h"

#include "UserSheet.h"
#include "HelpClass.h"
#include "Admin.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSPAdminView

IMPLEMENT_DYNCREATE(CSPAdminView, CListView)

BEGIN_MESSAGE_MAP(CSPAdminView, CListView)
	//{{AFX_MSG_MAP(CSPAdminView)
	ON_COMMAND(IDD_NEWUSER, OnNewuser)
	ON_COMMAND(IDD_EDITUSER, OnEdituser)
	ON_COMMAND(IDD_DELUSER, OnDeluser)
	ON_UPDATE_COMMAND_UI(IDD_EDITUSER, OnUpdateEdituser)
	ON_UPDATE_COMMAND_UI(IDD_DELUSER, OnUpdateDeluser)
	ON_WM_KEYUP()
	ON_WM_RBUTTONDOWN()
	ON_COMMAND(IDD_DUBLICATEUSER, OnDublicateuser)
	ON_UPDATE_COMMAND_UI(IDD_DUBLICATEUSER, OnUpdateDublicateuser)
	ON_COMMAND(ID_EDIT_CUT, OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, OnUpdateEditCut)
	ON_COMMAND(ID_EDIT_COPY, OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, OnUpdateEditPaste)
	ON_WM_LBUTTONDBLCLK()
	//}}AFX_MSG_MAP
	// Standard-Druckbefehle
	ON_COMMAND(ID_FILE_PRINT, CListView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CListView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CListView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSPAdminView Konstruktion/Destruktion

CSPAdminView::CSPAdminView()
{
	m_pMemUser = NULL;			// Zwischenablage leer
	m_bInitialized = false;
}

CSPAdminView::~CSPAdminView()
{
}

BOOL CSPAdminView::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style += LVS_REPORT | LVS_SINGLESEL;

	return CListView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CSPAdminView Zeichnen

void CSPAdminView::OnDraw(CDC* pDC)
{
	CSPAdminDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	// ZU ERLEDIGEN: Hier Code zum Zeichnen der ursprünglichen Daten hinzufügen
}

void CSPAdminView::OnInitialUpdate()
{
	CListView::OnInitialUpdate();

	GetDocument()->m_pView = this;

	GetListCtrl().SetExtendedStyle(	LVS_EX_FULLROWSELECT | 
									LVS_EX_GRIDLINES |
									LVS_EX_UNDERLINEHOT |
									LVS_EX_ONECLICKACTIVATE);

	if (m_bInitialized) return;

	GetListCtrl().InsertColumn(0, "Name", LVCFMT_LEFT, 100, 0);
	GetListCtrl().InsertColumn(1, "Gruppen", LVCFMT_LEFT, 400, 1);
	GetListCtrl().InsertColumn(2, "Modifikationen", LVCFMT_LEFT, 100, 2);

	m_bInitialized = true;
}

/////////////////////////////////////////////////////////////////////////////
// CSPAdminView Drucken

BOOL CSPAdminView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// Standardvorbereitung
	return DoPreparePrinting(pInfo);
}

void CSPAdminView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// ZU ERLEDIGEN: Zusätzliche Initialisierung vor dem Drucken hier einfügen
}

void CSPAdminView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// ZU ERLEDIGEN: Hier Bereinigungsarbeiten nach dem Drucken einfügen
}

/////////////////////////////////////////////////////////////////////////////
// CSPAdminView Diagnose

#ifdef _DEBUG
void CSPAdminView::AssertValid() const
{
	CListView::AssertValid();
}

void CSPAdminView::Dump(CDumpContext& dc) const
{
	CListView::Dump(dc);
}

CSPAdminDoc* CSPAdminView::GetDocument() // Die endgültige (nicht zur Fehlersuche kompilierte) Version ist Inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CSPAdminDoc)));
	return (CSPAdminDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CSPAdminView Nachrichten-Handler

void CSPAdminView::OnNewuser() 
{
	CUserSheet*		pSheet = new CUserSheet("Benutzer", PS_MODE_NEW, NULL, this);

	if (pSheet->DoModal() == IDOK) {
		CAdmUser* pUser = pSheet->GetUser();
		ASSERT(pUser);
		GetDocument()->m_UserList.AddUser(pUser);
		RedrawList();
		GetDocument()->SetModifiedFlag();
	}
}

void CSPAdminView::OnEdituser() 
{
	int pos = GetListCtrl().GetSelectionMark();
	if (pos == CB_ERR) return;

	CString user = GetListCtrl().GetItemText(pos, 0);
	CAdmUser* pUser = GetDocument()->m_UserList.FindUserByName(user);

	CUserSheet*		pSheet = new CUserSheet("Benutzer", PS_MODE_EDIT, pUser, this);

	if (pSheet->DoModal() == IDOK) {
		RedrawList();
		GetDocument()->SetModifiedFlag();
	}

	delete pSheet;
}

void CSPAdminView::OnDeluser() 
{
	int sel = GetListCtrl().GetSelectionMark();
	CString user = GetListCtrl().GetItemText(sel, 0);
	if (user.IsEmpty()) return;
	if (AfxMessageBox("Benutzer: " + user + "\nwirklich löschen?", 
		MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) == IDYES) {
		GetDocument()->m_UserList.RemoveUser(user);
		GetDocument()->SetModifiedFlag();
		RedrawList();
	}
}

void CSPAdminView::RedrawList()
{
	GetListCtrl().DeleteAllItems();
	POSITION p = GetDocument()->m_UserList.GetHeadPosition();
	int i = 0;
	while(p) {
		CAdmUser *u = (CAdmUser*) GetDocument()->m_UserList.GetAt(p);
		GetDocument()->m_UserList.GetNext(p);
		LV_ITEM aListItem;
		aListItem.cchTextMax = 40;
		aListItem.mask =(LVIF_TEXT|LVIF_IMAGE);
		aListItem.iImage = 6;
		aListItem.pszText = u->user.GetBuffer(128);
		aListItem.iItem = i;
		aListItem.iSubItem= 0;
		GetListCtrl().InsertItem(&aListItem);

		CString grptext;

		if (u->groups &  CLASS_admin) grptext += "Admin,";
		if (u->groups &  CLASS_catalog_manager ) grptext += "Catalog-Manager,";
		if (u->groups &  CLASS_order_manager) grptext += "Order-Manager,";
		if (u->groups &  CLASS_general_manager) grptext += "General-Manager,";
		if (u->groups &  CLASS_soperator_user) grptext += "Shop-Operator,";

		aListItem.pszText = grptext.GetBuffer(128);
		aListItem.iItem = i;
		aListItem.iSubItem= 1;
		GetListCtrl().SetItem(&aListItem);

		++i ;
	}


}

void CSPAdminView::OnUpdateEdituser(CCmdUI* pCmdUI) 
{
	if (GetListCtrl().GetSelectionMark() > -1)
		pCmdUI->Enable(TRUE);	
	else 
		pCmdUI->Enable(FALSE);
}

void CSPAdminView::OnUpdateDeluser(CCmdUI* pCmdUI) 
{
	if (GetListCtrl().GetSelectionMark() > -1)
		pCmdUI->Enable(TRUE);	
	else 
		pCmdUI->Enable(FALSE);	
}

void CSPAdminView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_DELETE)	{
		OnDeluser();
	}
	CListView::OnKeyUp(nChar, nRepCnt, nFlags);
}

void CSPAdminView::OnRButtonDown(UINT nFlags, CPoint point) 
{
	CListView::OnRButtonDown(nFlags, point);
	
	ClientToScreen(&point);
	CMenu m;
	m.CreatePopupMenu();
	m.AppendMenu(MF_STRING, MH_NEWUSER, "Neuer Benutzer"); 
	
	if (GetListCtrl().GetSelectionMark() > -1) {
		m.AppendMenu(MF_STRING, MH_EDITUSER, "Benutzer bearbeiten"); 
	} else {
		m.AppendMenu(MF_STRING | MF_GRAYED, MH_EDITUSER, "Benutzer bearbeiten"); 
	}
	
	m.AppendMenu(MF_SEPARATOR);
	
	if (GetListCtrl().GetSelectionMark() > -1) {
		m.AppendMenu(MF_STRING, MH_EDITCOPY, "Kopieren"); 
		m.AppendMenu(MF_STRING, MH_EDITCUT, "Ausschneiden"); 
	} else {
		m.AppendMenu(MF_STRING | MF_GRAYED, MH_EDITCOPY, "Kopieren"); 
		m.AppendMenu(MF_STRING | MF_GRAYED, MH_EDITCUT, "Ausschneiden"); 
	}

	if (m_pMemUser)
		m.AppendMenu(MF_STRING, MH_EDITPASTE, "Einfügen"); 
	else
		m.AppendMenu(MF_STRING | MF_GRAYED, MH_EDITPASTE, "Einfügen"); 

	m.AppendMenu(MF_SEPARATOR);

	if (GetListCtrl().GetSelectionMark() > -1) {
		m.AppendMenu(MF_STRING, MH_DELUSER, "Benutzer löschen"); 
	} else {
		m.AppendMenu(MF_STRING | MF_GRAYED, MH_DELUSER, "Benutzer löschen"); 
	}
	m.TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, point.x, point.y, this);
}

BOOL CSPAdminView::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	switch (wParam) {
	case MH_NEWUSER:		OnNewuser();
							break;
	case MH_EDITUSER:		OnEdituser();
							break;
	case MH_DUBLICATEUSER:	OnDublicateuser();
							break;
	case MH_DELUSER:		OnDeluser();
							break;
	case MH_EDITCOPY:		OnEditCopy();
							break;
	case MH_EDITCUT:		OnEditCut();
							break;
	case MH_EDITPASTE:		OnEditPaste();
							break;
	}
	
	return CListView::OnCommand(wParam, lParam);
}

void CSPAdminView::OnDublicateuser() 
{
	int i = GetListCtrl().GetSelectionMark();
	if (i == -1) return;
	CString user = GetListCtrl().GetItemText(i, 0);
	CAdmUser* pUser = GetDocument()->m_UserList.FindUserByName(user);
	ASSERT(pUser);

	DuplicateUser(pUser);
}

void CSPAdminView::OnUpdateDublicateuser(CCmdUI* pCmdUI) 
{
	if (GetListCtrl().GetSelectionMark() > -1)
		pCmdUI->Enable(TRUE);	
	else 
		pCmdUI->Enable(FALSE);	
}

void CSPAdminView::OnEditCut() 
{
	int i = GetListCtrl().GetSelectionMark();
	if (i > -1) {
		if (m_pMemUser) {
			delete m_pMemUser;
		}
		CString suser = GetListCtrl().GetItemText(i, 0);
		ASSERT(!suser.IsEmpty());
		CAdmUser* pu = GetDocument()->m_UserList.FindUserByName(suser);
		ASSERT(pu);
		m_pMemUser = new CAdmUser(pu);
		GetDocument()->m_UserList.RemoveUser(pu->user);
		RedrawList();
		GetDocument()->SetModifiedFlag();
	}
}

void CSPAdminView::OnUpdateEditCut(CCmdUI* pCmdUI) 
{
	if (GetListCtrl().GetSelectionMark() > -1)
		pCmdUI->Enable(TRUE);	
	else 
		pCmdUI->Enable(FALSE);
}

void CSPAdminView::OnEditCopy() 
{
	int i = GetListCtrl().GetSelectionMark();
	if (i > -1) {
		if (m_pMemUser) {
			delete m_pMemUser;
		}
		CString suser = GetListCtrl().GetItemText(i, 0);
		ASSERT(!suser.IsEmpty());
		CAdmUser* pu = GetDocument()->m_UserList.FindUserByName(suser);
		ASSERT(pu);
		m_pMemUser = new CAdmUser(pu);
	}
}

void CSPAdminView::OnUpdateEditCopy(CCmdUI* pCmdUI) 
{
	if (GetListCtrl().GetSelectionMark() > -1)
		pCmdUI->Enable(TRUE);	
	else 
		pCmdUI->Enable(FALSE);
}

void CSPAdminView::OnEditPaste() 
{
	if (!m_pMemUser) return;
	
	CAdmUser* pNew = new CAdmUser(m_pMemUser);
	bool ok;
	do {
		pNew->user = "_" + pNew->user;
		ok = GetDocument()->m_UserList.AddUser(pNew);
	} while (!ok);
	
	RedrawList();
	GetDocument()->SetModifiedFlag();
}

void CSPAdminView::OnUpdateEditPaste(CCmdUI* pCmdUI) 
{
	if (m_pMemUser)
		pCmdUI->Enable(TRUE);	
	else 
		pCmdUI->Enable(FALSE);
}

void CSPAdminView::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (GetListCtrl().GetSelectionMark() == -1)	return;
	OnEdituser();
	CListView::OnLButtonDblClk(nFlags, point);
}

bool CSPAdminView::DuplicateUser(CAdmUser *pUser)
{
	ASSERT(pUser);
	CUserSheet*		pSheet = 
		new CUserSheet("Benutzer", PS_MODE_DUPLICATE, pUser, this);

	if (pSheet->DoModal() == IDOK) {
		CAdmUser* pUserNew = pSheet->GetUser();
		GetDocument()->m_UserList.AddUser(pUserNew);
		RedrawList();
		GetDocument()->SetModifiedFlag();
		delete pSheet;
		return true;
	}
	delete pSheet;
	return false;
}
