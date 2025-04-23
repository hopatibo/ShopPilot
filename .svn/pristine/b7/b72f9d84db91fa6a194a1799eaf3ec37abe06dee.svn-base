// OrderLZAusw.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderLZAusw.h"
#include "CatObj.h"
#include "mylists.h"
#include ".\orderlzausw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderLZAusw 


COrderLZAusw::COrderLZAusw(CWnd* pParent /*=NULL*/)
	: CDialog(COrderLZAusw::IDD, pParent)
{
	//{{AFX_DATA_INIT(COrderLZAusw)
	//}}AFX_DATA_INIT
}



void COrderLZAusw::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderLZAusw)
	DDX_Control(pDX, IDC_LIST, m_checklist);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COrderLZAusw, CDialog)
	//{{AFX_MSG_MAP(COrderLZAusw)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_ALLEAN, OnBnClickedAllean)
	ON_BN_CLICKED(IDC_ALLEAUS, OnBnClickedAlleaus)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderLZAusw 

BOOL COrderLZAusw::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	int i =0;
	POSITION p = zones->GetHeadPosition();
	while (p) {
		CLieferzone *pz = zones->GetAt(p);
		i = m_checklist.AddString(pz->bezeichnung + " " + pz->anzeige);
		int k = 0;
		k = auf->lieferzonen.GetUpperBound();
		for (int z = 0; z <= k; ++z) {
			if (auf->lieferzonen[z] == pz->ZonenId) {
				m_checklist.SetCheck(i,1);
			}
		}
		m_checklist.SetItemData(i,pz->ZonenId);
		zones->GetNext(p);
	}

	UpdateData(FALSE);

	CString titel;
	titel.Format("Lieferzonen für %s",auf->bezeichnung);
	SetWindowText(titel);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void COrderLZAusw::OnOK() 
{
	int i = 0;
	while (m_checklist.GetCount() > i) {
		// ist angecklickt ?
		if (m_checklist.GetCheck(i)) {
			// ja: ist es schon eingetragen ?
			int k = auf->lieferzonen.GetUpperBound();
			BOOL found = FALSE;
			int z =0;
			int id = (int) m_checklist.GetItemData(i);
			while ( z <= k) {
				if (id == auf->lieferzonen[z]) {
					found = TRUE;
					break;
				}
				++z;
			}
			// nein: neu erzeugen
			if (!found) {
				auf->lieferzonen.Add(id);
			}
		} else {
			int k = auf->lieferzonen.GetUpperBound();
			BOOL found = FALSE;
			int z = 0;
			int id = (int) m_checklist.GetItemData(i);
			while ( z <= k) {
				if (id == auf->lieferzonen[z]) {
					found = TRUE;
					break;
				}
				++z;
			}
			// ja: löschen
			if (found) {
				auf->lieferzonen.RemoveAt(z);
			}
		}
		++i;
	}

	
	CDialog::OnOK();
}

void COrderLZAusw::OnBnClickedAllean()
{
	int k = 0;
	k = m_checklist.GetCount();
	for (int z = 0; z <= k; ++z) {
		m_checklist.SetCheck(z,1);
	}
}

void COrderLZAusw::OnBnClickedAlleaus()
{
	int k = 0;
	k = m_checklist.GetCount();
	for (int z = 0; z <= k; ++z) {
		m_checklist.SetCheck(z,0);
	}
}
