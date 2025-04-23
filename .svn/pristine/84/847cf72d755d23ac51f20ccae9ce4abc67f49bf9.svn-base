// OrderGewichtsklassenInput.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OrderGewichtsklassenInput.h"
#include ".\ordergewichtsklasseninput.h"


// COrderGewichtsklassenInput-Dialogfeld

IMPLEMENT_DYNAMIC(COrderGewichtsklassenInput, CDialog)
COrderGewichtsklassenInput::COrderGewichtsklassenInput(CLieferzone* pZone, int iKlasse, CWnd* pParent /*=NULL*/)
	: CDialog(COrderGewichtsklassenInput::IDD, pParent)
	, m_iKlasse(0)
	, m_iZuschlag(0)
{
	VERIFY(pZone);
	m_pZone = pZone;
	m_iEditKlasse = iKlasse;
}

COrderGewichtsklassenInput::~COrderGewichtsklassenInput()
{
}

void COrderGewichtsklassenInput::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_KLASSE, m_iKlasse);
	DDX_Text(pDX, IDC_EDIT_ZUSCHLAG, m_iZuschlag);
	DDV_MinMaxInt(pDX, m_iKlasse, 0, 999999999);
	DDV_MinMaxInt(pDX, m_iZuschlag, 0, 999999999);
}


BEGIN_MESSAGE_MAP(COrderGewichtsklassenInput, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// COrderGewichtsklassenInput-Meldungshandler

BOOL COrderGewichtsklassenInput::CheckKlasse(int klasse)
{
	int i = 0;
	while (i < m_pZone->m_klassen.GetSize()) 
	{
		
	}
	return 0;
}

void COrderGewichtsklassenInput::OnBnClickedOk()
{
	UpdateData();
	if ((m_pZone->FindKlasse(m_iKlasse) == -1) || (m_iEditKlasse >= 0))
	{
		OnOK();
	} else 	{
		AfxMessageBox("Klasse wird schon verwendet!");
	}
}



BOOL COrderGewichtsklassenInput::OnInitDialog()
{
	CDialog::OnInitDialog();

	if (m_iEditKlasse >= 0) 
	{
		CButton *pbtn = (CButton*)GetDlgItem(IDC_EDIT_KLASSE);
		pbtn->EnableWindow(FALSE);

		int i = m_pZone->FindKlasse(m_iEditKlasse);

		m_iKlasse = m_iEditKlasse;
		m_iZuschlag = m_pZone->m_zuschlaege.GetAt(i);
	}

	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

BOOL COrderGewichtsklassenInput::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
{
	return CDialog::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}
