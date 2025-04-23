// AddSynonym.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "AddSynonym.h"
#include "synonym.h"
#include ".\addsynonym.h"


// CAddSynonym-Dialogfeld

IMPLEMENT_DYNAMIC(CAddSynonym, CDialog)
CAddSynonym::CAddSynonym(CString synKey,bool bSynkeyEDIT_disabled, CWnd* pParent /*=NULL*/)
	: CDialog(CAddSynonym::IDD, pParent)
	, m_synonym(_T(""))
	, m_synKey(_T(synKey))
	, m_bKeyEditDisabled(_T(bSynkeyEDIT_disabled))
{
}

CAddSynonym::~CAddSynonym()
{
}

void CAddSynonym::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_SYNONYM, m_synonym);
	DDX_Text(pDX, IDC_SYNKEY, m_synKey);
	DDX_Control(pDX, IDC_SYNKEY, m_cSynkey);
}


BEGIN_MESSAGE_MAP(CAddSynonym, CDialog)
END_MESSAGE_MAP()


// CAddSynonym-Meldungshandler

BOOL CAddSynonym::OnInitDialog()
{
	CDialog::OnInitDialog();

	if (m_bKeyEditDisabled)
	{
		m_cSynkey.SetReadOnly();
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CAddSynonym::OnOK()
{
	CString sKey = "";  
	CString sSyn = "";  
	GetDlgItemText(IDC_SYNKEY, sKey);
	GetDlgItemText(IDC_SYNONYM, sSyn);
	if (sKey.Trim(" ").GetLength() == 0 ||  sSyn.Trim(" ").GetLength() == 0)
	{
		AfxMessageBox("Bitte tragen Sie in beide Felder etwas ein!");
		return;
	}
	bool found = false;
	POSITION pos = (((CIstoolApp*) AfxGetApp())->GetDocument()->m_shop).m_SynonymList.GetHeadPosition();
		while(pos)
		{
			CSynonym* syn = (CSynonym*)(((CIstoolApp*) AfxGetApp())->GetDocument()->m_shop).m_SynonymList.GetAt(pos);
			if (syn->GetSynKey() == sKey)
			{
				found = true;
				break;
			}
			(((CIstoolApp*) AfxGetApp())->GetDocument()->m_shop).m_SynonymList.GetNext(pos);
		}
	if (found)
	{
		AfxMessageBox("Synonym für \""+ sKey + "\" schon vorhanden!");
		return;
	}

	CDialog::OnOK();
}
