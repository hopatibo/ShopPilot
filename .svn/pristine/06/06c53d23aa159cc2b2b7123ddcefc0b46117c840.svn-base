// Datenban_Config_Ext_Dlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "shop.h"
#include "Datenban_Config_Ext_Dlg.h"
#include ".\datenban_config_ext_dlg.h"


// CDatenban_Config_Ext_Dlg-Dialogfeld

IMPLEMENT_DYNAMIC(CDatenban_Config_Ext_Dlg, CDialog)
CDatenban_Config_Ext_Dlg::CDatenban_Config_Ext_Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDatenban_Config_Ext_Dlg::IDD, pParent)
	, m_dsnstr(_T(""))
{
}

CDatenban_Config_Ext_Dlg::~CDatenban_Config_Ext_Dlg()
{
}

void CDatenban_Config_Ext_Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_DSNSTR, m_dsnstr);
}


BEGIN_MESSAGE_MAP(CDatenban_Config_Ext_Dlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
END_MESSAGE_MAP()


// CDatenban_Config_Ext_Dlg-Meldungshandler

void CDatenban_Config_Ext_Dlg::OnBnClickedButton1()
{
	int i = 0;
	CString odbc = m_dsnstr.Tokenize(";", i);
	if (odbc == "ODBC") {
		m_dsnstr = m_dsnstr.Right(m_dsnstr.GetLength()- i);
		CIstoolDoc *pdoc = pISTOOLDOC;
		CString driver = pdoc->m_shop.db_vend_driver
			[pdoc->m_shop.db_vend];
		m_dsnstr = driver + m_dsnstr;
	}
	UpdateData(FALSE);
}
