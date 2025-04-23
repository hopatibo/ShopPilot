// OrderGewichtsklassen.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderGewichtsklassen.h"
#include ".\ordergewichtsklassen.h"
#include ".\ordergewichtsklasseninput.h"
#include "catobj.h"
#include "catattrib.h"



// COrderGewichtsklassen-Dialogfeld

IMPLEMENT_DYNAMIC(COrderGewichtsklassen, CDialog)
COrderGewichtsklassen::COrderGewichtsklassen(CLieferzone* pZone, CWnd* pParent /*=NULL*/)
	: CDialog(COrderGewichtsklassen::IDD, pParent)
{
	ASSERT(pZone);
	m_pZone = pZone;
	index = -1;
	xshipping_exists = FALSE;

}

COrderGewichtsklassen::~COrderGewichtsklassen()
{
}

void COrderGewichtsklassen::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_KLASSEN, m_ctrlList);
}


BEGIN_MESSAGE_MAP(COrderGewichtsklassen, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_ABBRUCH, OnBnClickedButtonAbbruch)
	ON_BN_CLICKED(IDC_BUTTON_NEU, OnBnClickedButtonNeu)
	ON_BN_CLICKED(IDC_BUTTON_BEARBEITEN, OnBnClickedButtonBearbeiten)
	ON_BN_CLICKED(IDC_BUTTON_LOESCHEN, OnBnClickedButtonLoeschen)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_KLASSEN, OnLvnItemchangedListKlassen)
END_MESSAGE_MAP()


// COrderGewichtsklassen-Meldungshandler
void COrderGewichtsklassen::OnOK()
{
	// Mehrfach definierte Klassen?
	CString klasse, zuschlag;

	m_pZone->m_klassen.RemoveAll();
	m_pZone->m_zuschlaege.RemoveAll();

	for (int i = 0; i < m_ctrlList.GetItemCount(); i++) 
	{
		m_pZone->AddKlasse(atoi(m_ctrlList.GetItemText(i, 0)), atoi(m_ctrlList.GetItemText(i, 1)));
	}
	
	CDialog::OnOK();
}

BOOL COrderGewichtsklassen::OnInitDialog()
{
	CDialog::OnInitDialog();

	POSITION pan = CItem::extra_attrib_name.GetHeadPosition();
	while (pan) {
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(pan);
		if (an->name == (CString) "XSHIPPING") {
			xshipping_exists = TRUE;
			break;
		}
		CItem::extra_attrib_name.GetNext(pan);
	}

	CRect r;
	m_ctrlList.GetWindowRect(&r);
	m_ctrlList.ModifyStyle(0, LVS_SHOWSELALWAYS | LVS_SINGLESEL);
	m_ctrlList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);

	if (xshipping_exists) {
		m_ctrlList.InsertColumn(0, "Klasse (XSHIPPING) >=", LVCFMT_LEFT, r.Width()/2-3);
		m_ctrlList.InsertColumn(1, "Zuschlag in Cent", LVCFMT_LEFT, r.Width()/2);
		this->SetWindowText("Versandkostenzuschläge mit XSHIPPING");
	} else {
		m_ctrlList.InsertColumn(0, "Warenwert >=", LVCFMT_LEFT, r.Width()/2-3);
		m_ctrlList.InsertColumn(1, "Zuschlag in Cent", LVCFMT_LEFT, r.Width()/2);
		this->SetWindowText("Versandkostenzuschläge ohne XSHIPPING");
	}

	// Die vorhandenen Klassen eintragen
	UpdateList();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void COrderGewichtsklassen::OnBnClickedButtonAbbruch()
{
	OnCancel();
}

void COrderGewichtsklassen::OnBnClickedButtonNeu()
{
	COrderGewichtsklassenInput dlg(this->m_pZone);
	if (dlg.DoModal() == IDOK) 
	{
		m_pZone->AddKlasse(dlg.m_iKlasse, dlg.m_iZuschlag);
		UpdateList();
	}
}

void COrderGewichtsklassen::OnBnClickedButtonBearbeiten()
{
	if (index == -1) return;
	int klasse = atoi(m_ctrlList.GetItemText(index, 0));
	COrderGewichtsklassenInput dlg(this->m_pZone, klasse);
	if (dlg.DoModal() == IDOK) 
	{
		int i = m_pZone->FindKlasse(klasse);
		m_pZone->m_zuschlaege.SetAt(i, dlg.m_iZuschlag);
		CString zuschlag = "";
		zuschlag.Format("%d", dlg.m_iZuschlag);
		m_ctrlList.SetItemText(index, 1, zuschlag);
	}
}

void COrderGewichtsklassen::OnBnClickedButtonLoeschen()
{
	int i = atoi(m_ctrlList.GetItemText(index, 0));
	i = m_pZone->FindKlasse(i);
	if (i >= 0)
	{
		m_pZone->m_klassen.RemoveAt(i);
		m_pZone->m_zuschlaege.RemoveAt(i);
		UpdateList();
	}
}

void COrderGewichtsklassen::OnLvnItemchangedListKlassen(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	index = pNMLV->iItem;
	if ((index >= 0) && (pNMLV->uNewState != 0)) {
		 (CButton*)	GetDlgItem(IDC_BUTTON_BEARBEITEN)->EnableWindow(TRUE);
		 (CButton*)	GetDlgItem(IDC_BUTTON_LOESCHEN)->EnableWindow(TRUE);
	} else {
		 (CButton*)	GetDlgItem(IDC_BUTTON_BEARBEITEN)->EnableWindow(FALSE);
		 (CButton*)	GetDlgItem(IDC_BUTTON_LOESCHEN)->EnableWindow(FALSE);
	}
	*pResult = 0;
}

void COrderGewichtsklassen::UpdateList(void)
{
	m_ctrlList.DeleteAllItems();
	int i = 0;
	while (i < m_pZone->m_klassen.GetSize()) 
	{
		int iKlasse = m_pZone->m_klassen.GetAt(i);
		int iZuschlag = m_pZone->m_zuschlaege.GetAt(i);
		CString klasse; klasse.Format("%d", iKlasse);
		CString zuschlag; zuschlag.Format("%d", iZuschlag);
		int pos = m_ctrlList.InsertItem(i, klasse);
		m_ctrlList.SetItemText(pos, 1, zuschlag);
		i++;
	}
	index = -1;
	(CButton*)	GetDlgItem(IDC_BUTTON_BEARBEITEN)->EnableWindow(FALSE);
	(CButton*)	GetDlgItem(IDC_BUTTON_LOESCHEN)->EnableWindow(FALSE);
}
