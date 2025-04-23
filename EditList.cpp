// EditList.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "catobj.h"

#include "EditList.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CEditList 


CEditList::CEditList(CIstoolDoc *doc, CWnd* pParent /*=NULL*/)
	: CDialog(CEditList::IDD, pParent)
{
	//{{AFX_DATA_INIT(CEditList)
	m_listenwerte = _T("");
	//}}AFX_DATA_INIT
	mydoc = doc;
}


void CEditList::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEditList)
	DDX_Control(pDX, IDC_LISTCOMBO, m_listcombo);
	DDX_Text(pDX, IDC_LISTENWERTE, m_listenwerte);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEditList, CDialog)
	//{{AFX_MSG_MAP(CEditList)
	ON_BN_CLICKED(ID_LIST_DELETE, OnListDelete)
	ON_CBN_EDITCHANGE(IDC_LISTCOMBO, OnEditchangeListcombo)
	ON_BN_CLICKED(ID_BEENDEN, OnBeenden)
	ON_CBN_SELENDOK(IDC_LISTCOMBO, OnSelendokListcombo)
	ON_CBN_KILLFOCUS(IDC_LISTCOMBO, OnKillfocusListcombo)
	ON_CBN_SELCHANGE(IDC_LISTCOMBO, OnSelchangeListcombo)
	ON_EN_KILLFOCUS(IDC_LISTENWERTE, OnKillfocusListenwerte)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CEditList 

void CEditList::OnListDelete() 
{
	CString t;
	m_listcombo.GetWindowText(t);
	if (t.GetLength() <= 1) return;
	// test, ob schon eingtragen
    POSITION l = mydoc->myalists.GetHeadPosition();
	while (l) { 
		CAList* pl = mydoc->myalists.GetAt(l);
		if (pl->GetIdNr() == t) {
			int i = m_listcombo.FindStringExact(0,t);
			if (i >= 0) m_listcombo.DeleteString(i); 
			mydoc->myalists.RemoveAt(l);
			delete pl;
			m_listenwerte = "";
			UpdateData(FALSE);
			return;
		}
		mydoc->myalists.GetNext(l);
	}
	
}

void CEditList::OnEditchangeListcombo() 
{
}

void CEditList::OnOK() 
{
	
}

BOOL CEditList::OnInitDialog() 
{
	CDialog::OnInitDialog();

    POSITION l = mydoc->myalists.GetHeadPosition();
	while (l) { 
		CAList* pl = mydoc->myalists.GetAt(l);
		int index = m_listcombo.AddString(pl->GetIdNr());
		m_listcombo.SetItemDataPtr(index,pl);
		mydoc->myalists.GetNext(l);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CEditList::OnBeenden() 
{
	// TODO: Code für die Behandlungsroutine der Steuerelement-Benachrichtigung hier einfügen
	CDialog::OnOK();
}

void CEditList::OnSelendokListcombo() 
{
}

void CEditList::OnKillfocusListcombo() 
{
	CString t;
	m_listcombo.GetWindowText(t);
	if (t.GetLength() <= 1) return;
	// test, ob schon eingtragen
    POSITION l = mydoc->myalists.GetHeadPosition();
	while (l) { 
		CAList* pl = mydoc->myalists.GetAt(l);
		if (pl->GetIdNr() == t) {
			m_listenwerte = pl->GetDescription();
			UpdateData(FALSE);
			return;
		}
		mydoc->myalists.GetNext(l);
	}
	// neu anlegen
	CAList* p = new CAList();
	p->setIdNr(t);
	mydoc->myalists.AddHead(p);
	int index = m_listcombo.AddString(t);
	m_listcombo.SetItemDataPtr(index,p);
	m_listenwerte = p->GetDescription();
	UpdateData(FALSE);
}

void CEditList::OnSelchangeListcombo() 
{
	CAList* p;
	int i = m_listcombo.GetCurSel();
	p = (CAList*) m_listcombo.GetItemDataPtr(i);
	m_listenwerte = p->GetDescription();
	UpdateData(FALSE);
}

void CEditList::OnKillfocusListenwerte() 
{
	CAList* p;
	CString t;
	m_listcombo.GetWindowText(t);
	if (t.GetLength() <= 1) return;
	int index = m_listcombo.FindString(0,t);
	if (index >= 0) {
		p = (CAList*) m_listcombo.GetItemDataPtr(index);
		UpdateData();
		p->setDescription(m_listenwerte);
	}
}
