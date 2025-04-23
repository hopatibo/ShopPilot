// Auftraege_bis_loeschen_dlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "Auftraege_bis_loeschen_dlg.h"
#include ".\auftraege_bis_loeschen_dlg.h"
#include "istooldoc.h"
#include "statobj.h"

// CAuftraege_bis_loeschen_dlg-Dialogfeld

IMPLEMENT_DYNAMIC(CAuftraege_bis_loeschen_dlg, CDialog)
CAuftraege_bis_loeschen_dlg::CAuftraege_bis_loeschen_dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAuftraege_bis_loeschen_dlg::IDD, pParent)
	, m_bis_loeschen(0)
{
}

CAuftraege_bis_loeschen_dlg::~CAuftraege_bis_loeschen_dlg()
{
}

void CAuftraege_bis_loeschen_dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_MonthCalCtrl(pDX, IDC_MONTHCALENDAR1, m_bis_loeschen);
}


BEGIN_MESSAGE_MAP(CAuftraege_bis_loeschen_dlg, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CAuftraege_bis_loeschen_dlg-Meldungshandler

BOOL CAuftraege_bis_loeschen_dlg::OnInitDialog()
{

	CTimeSpan m13( 395,0,0,0 );
	m_bis_loeschen = CTime::GetCurrentTime() - m13;
	CDialog::OnInitDialog();
	
	// TODO:  hier zusätzliche Initialisierung hinzufügen.

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CAuftraege_bis_loeschen_dlg::OnBnClickedOk()
{
	int count = 0;
	int todelete = 0;
	CIstoolDoc* pdoc = (CIstoolDoc*) pISTOOLDOC;
	UpdateData(TRUE);


	if (! pdoc->mystats.IsEmpty()) {
		CStatObj *p = pdoc->mystats.GetHead();
		count = p->myorders.GetCount();
		POSITION i = p->myorders.GetHeadPosition();
		while (i) {
			COrderItem* oi = p->myorders.GetAt(i);
			if (oi->rtime < m_bis_loeschen) 
				++todelete;
			p->myorders.GetNext(i);
		}
		CString temp;
		temp.Format("Insgeamt %d Aufträge gespeichert. Wenn Sie mit Ja bestätigen werden hiervon die ältesten %d Aufträge gelöscht.\n",
				        count, todelete); 
		if (IDYES == pdoc->m_shop.myMsgBox(temp,MB_YESNO)) {

		i = p->myorders.GetTailPosition();
		while (i) {
			COrderItem* oi = p->myorders.GetAt(i);
			if (oi->rtime < m_bis_loeschen) { 
				p->myorders.RemoveAt(i);
				delete oi;
			}
			p->myorders.GetPrev(i);
		}

			OnOK();
		}
	}	
}


