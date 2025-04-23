// OrderZKDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "shop.h"
#include "OrderZKDlg.h"
#include "Util.h"
#include "pilotini.h"
#include "FileDialogs.h"
#include <process.h>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderZKDlg 



COrderZKDlg::COrderZKDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COrderZKDlg::IDD, pParent)
	, m_zakommentar(_T(""))
{
	//{{AFX_DATA_INIT(COrderZKDlg)
	m_kabsolut = COleCurrency(0, 0);
	m_kprozentual = 0.0;
	m_ktext = _T("");
	m_template = _T("");
	m_mailvorlage = _T("");
	m_zszuordnung = 0;
	m_kabsbis = COleCurrency(0, 0);
	//}}AFX_DATA_INIT
	m_anzahlparameter = 0;
}


void COrderZKDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COrderZKDlg)
	DDX_Text(pDX, IDC_KABSOLUT, m_kabsolut);
	DDX_Text(pDX, IDC_KPROZENTUAL, m_kprozentual);
	DDX_Text(pDX, IDC_KTEXT, m_ktext);
	DDX_Text(pDX, IDC_BESTELLFORMULAR, m_template);
	DDX_Text(pDX, IDC_MAILVORLAGE, m_mailvorlage);
	DDX_Text(pDX, IDC_ZSZUORDNUNG, m_zszuordnung);
	DDV_MinMaxInt(pDX, m_zszuordnung, 0,9999999);
	DDX_Text(pDX, IDC_KABSBIS, m_kabsbis);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_ZAKOMMENTAR, m_zakommentar);
}


BEGIN_MESSAGE_MAP(COrderZKDlg, CDialog)
	//{{AFX_MSG_MAP(COrderZKDlg)
	ON_BN_CLICKED(IDC_VORLAGE, OnVorlage)
	ON_BN_CLICKED(IDC_VORLAGE2, OnVorlage2)
	ON_BN_CLICKED(IDC_EDIT, OnEdit)
	ON_BN_CLICKED(IDC_EDIT4, OnEdit4)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COrderZKDlg 

void COrderZKDlg::OnVorlage() 
{
	UpdateData();

	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);

	UpdateData(FALSE);
}

void COrderZKDlg::OnVorlage2() 
{
	UpdateData();
	char *filter ="Mail-Vorlage (*.txt)|*.txt|HTML-Mail Vorlage (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.txt",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_mailvorlage=CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);

	UpdateData(FALSE);
}

void COrderZKDlg::OnOK() 
{
	BOOL found = false;
	UpdateData();
	for (int i=0; CShop::Zahlungssysteme[i].ZSCode > 0; ++i) {
		if (m_zszuordnung == CShop::Zahlungssysteme[i].ZSCode) {
			m_anzahlparameter = CShop::Zahlungssysteme[i].NrZahlungsparameter;
			if (m_anzahlparameter > 0)
				AfxMessageBox("Zahlungssystem " + (CString) CShop::Zahlungssysteme[i].ZSName + " gewählt\n\
ACHTUNG! das Zahlungssystem benötigt weitere Parameter",MB_ICONINFORMATION);
			else
				AfxMessageBox("Zahlungssystem " + (CString) CShop::Zahlungssysteme[i].ZSName + " gewählt",MB_ICONINFORMATION);

			found = true;
		}
	}
	if (!found) AfxMessageBox("Zahlungssystem Standard gewählt\nFür alle Zahlungsarten die der Händler selbst abwickelt",MB_ICONINFORMATION);
	CDialog::OnOK();
}

void COrderZKDlg::OnEdit() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

void COrderZKDlg::OnEdit4() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_mailvorlage);
}
