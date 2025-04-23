// EditList.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "catobj.h"
#include "alisteditsheet.h"

#include "AListEditPage_adv.h"
#include ".\alisteditpage_adv.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CEditList 

IMPLEMENT_DYNAMIC(CAListEditPage_adv, CPropertyPage)
CAListEditPage_adv::CAListEditPage_adv(CAListEditSheet *pSheet)
	: CPropertyPage(CAListEditPage_adv::IDD)
{
	m_pSheet = pSheet;
	//{{AFX_DATA_INIT(CEditList)
	m_listenwerte = _T("");
	//}}AFX_DATA_INIT
}

CAListEditPage_adv::~CAListEditPage_adv() {

}

void CAListEditPage_adv::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAListEditPage_adv)
	DDX_Control(pDX, IDC_LISTCOMBO, m_listcombo);
	DDX_Text(pDX, IDC_LISTENWERTE, m_listenwerte);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAListEditPage_adv, CPropertyPage)
	//{{AFX_MSG_MAP(CAListEditPage_adv)
	ON_BN_CLICKED(ID_LIST_DELETE, OnListDelete)
	ON_CBN_EDITCHANGE(IDC_LISTCOMBO, OnEditchangeListcombo)
	ON_CBN_SELENDOK(IDC_LISTCOMBO, OnSelendokListcombo)
	ON_CBN_KILLFOCUS(IDC_LISTCOMBO, OnKillfocusListcombo)
	ON_CBN_SELCHANGE(IDC_LISTCOMBO, OnSelchangeListcombo)
	ON_EN_KILLFOCUS(IDC_LISTENWERTE, OnKillfocusListenwerte)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CEditList 

void CAListEditPage_adv::OnListDelete() 
{
	CString t;
	m_listcombo.GetWindowText(t);
	if (t.GetLength() <= 1) return;
	// test, ob schon eingtragen
    POSITION l = m_pSheet->m_listWork.GetHeadPosition();
	while (l) { 
		CAList* pl = m_pSheet->m_listWork.GetAt(l);
		if (pl->GetIdNr() == t) {
			// Prüfen, ob Liste noch bei Artikeln eingetragen ist
			BOOL bFound = m_pSheet->CheckItemsOnListDeletion(t);

			if (!bFound) {
				AfxMessageBox("Diese Liste wird noch bei mindestens einem Artikel verwendet!\nBitte tragen Sie die Liste zunächst aus den im Suchergebnis angezeigten Artikeln aus.");
				return;
			}
		
			int i = m_listcombo.FindStringExact(0,t);
			if (i >= 0) m_listcombo.DeleteString(i); 
			m_pSheet->m_listWork.RemoveAt(l);
			delete pl;
			m_listenwerte = "";
			UpdateData(FALSE);
			return;
		}
		m_pSheet->m_listWork.GetNext(l);
	}
	
}

void CAListEditPage_adv::OnEditchangeListcombo() 
{
}

void CAListEditPage_adv::OnOK() 
{
	
}

BOOL CAListEditPage_adv::OnInitDialog() 
{
	CDialog::OnInitDialog();

    

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CAListEditPage_adv::OnSelendokListcombo() 
{
}

void CAListEditPage_adv::OnKillfocusListcombo() 
{
	CString t;
	m_listcombo.GetWindowText(t);
	if (t.GetLength() <= 1) return;
	// test, ob schon eingtragen
    POSITION l = m_pSheet->m_listWork.GetHeadPosition();
	while (l) { 
		CAList* pl = m_pSheet->m_listWork.GetAt(l);
		if (pl->GetIdNr() == t) {
			m_listenwerte = pl->GetDescription();
			UpdateData(FALSE);
			return;
		}
		m_pSheet->m_listWork.GetNext(l);
	}
	// neu anlegen
	CAList* p = new CAList();
	p->setIdNr(t);
	m_pSheet->m_listWork.AddHead(p);
	int index = m_listcombo.AddString(t);
	m_listcombo.SetItemDataPtr(index,p);
	m_listenwerte = p->GetDescription();
	UpdateData(FALSE);
}

void CAListEditPage_adv::OnSelchangeListcombo() 
{
	CAList* p;
	int i = m_listcombo.GetCurSel();
	p = (CAList*) m_listcombo.GetItemDataPtr(i);
	m_listenwerte = p->GetDescription();
	UpdateData(FALSE);
}

void CAListEditPage_adv::OnKillfocusListenwerte() 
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

BOOL CAListEditPage_adv::OnSetActive()
{
	m_pSheet->m_pLastActivePage = this;
	RebuildCombobox();
	return CPropertyPage::OnSetActive();
}

BOOL CAListEditPage_adv::RebuildCombobox(void)
{
	m_listcombo.ResetContent();
	POSITION l = m_pSheet->m_listWork.GetHeadPosition();
	while (l) { 
		CAList* pl = m_pSheet->m_listWork.GetAt(l);
		int index = m_listcombo.AddString(pl->GetIdNr());
		m_listcombo.SetItemDataPtr(index,pl);
		m_pSheet->m_listWork.GetNext(l);
	}
	return 1;
}
