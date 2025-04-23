// OrderZAAusw.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderZAAusw.h"
#include "CatObj.h"
#include "mylists.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderZAAusw 


COrderZAAusw::COrderZAAusw(CWnd* pParent /*=NULL*/)
	: CDialog(COrderZAAusw::IDD, pParent)
{
	//{{AFX_DATA_INIT(COrderZAAusw)
	//}}AFX_DATA_INIT
}



void COrderZAAusw::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderZAAusw)
	DDX_Control(pDX, IDC_LIST, m_checklist);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COrderZAAusw, CDialog)
	//{{AFX_MSG_MAP(COrderZAAusw)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderZAAusw 

BOOL COrderZAAusw::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	int i =0;
	POSITION p = zahlarten->GetHeadPosition();
	while (p) {
		CAufschlag *auf = zahlarten->GetAt(p);
		i = m_checklist.AddString(auf->bezeichnung);
		int k = 0;
		k = auf->lieferzonen.GetUpperBound();
		for (int z = 0; z <= k; ++z) {
			if (auf->lieferzonen[z] == zone->ZonenId) {
				m_checklist.SetCheck(i,1);
			}
		}
		m_checklist.SetItemData(i,(unsigned long) auf);
		zahlarten->GetNext(p);
	}

	UpdateData(FALSE);

	CString titel;
	titel.Format("Zahlungsarten für %s",zone->bezeichnung);
	SetWindowText(titel);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void COrderZAAusw::OnOK() 
{
	int i = 0;
	while (m_checklist.GetCount() > i) {
 		 CAufschlag *auf = (CAufschlag*) m_checklist.GetItemData(i);
		// ist angecklickt ?
		if (m_checklist.GetCheck(i)) {
			// ja: ist es schon eingetragen ?
			int k = auf->lieferzonen.GetUpperBound();
			BOOL found = FALSE;
			int z =0;
			int id = (int) zone->ZonenId;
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
			int id = (int) zone->ZonenId;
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
