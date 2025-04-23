// HaendlerErw.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "HaendlerErw.h"
#include <process.h>
#include "Util.h"
#include "pilotini.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CHaendlerErw 


CHaendlerErw::CHaendlerErw(CWnd* pParent /*=NULL*/)
	: CDialog(CHaendlerErw::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHaendlerErw)
	m_vorlage2_haendler = _T("");
	m_email2_order = _T("");
	m_email_formular = _T("");
	//}}AFX_DATA_INIT
}


void CHaendlerErw::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHaendlerErw)
	DDX_Text(pDX, IDC_VORLAGE2_HAENDLER, m_vorlage2_haendler);
	DDX_Text(pDX, IDC_EMAIL2_ORDER, m_email2_order);
	DDX_Text(pDX, IDC_EMAIL_FORMULAR, m_email_formular);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHaendlerErw, CDialog)
	//{{AFX_MSG_MAP(CHaendlerErw)
	ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
	ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CHaendlerErw 

void CHaendlerErw::OnEditvorlage2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_vorlage2_haendler);
}

void CHaendlerErw::OnVorlAusw2() 
{
	UpdateData();
	char *filter ="Mail-Vorlage (*.txt)|*.txt|HTML-Mail Vorlage (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";

	CFileDialog fd(TRUE,NULL,m_VorlagenVerz + "\\*.txt",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	if (fd.DoModal() == IDOK)
		m_vorlage2_haendler = CUtil::xGetFile(fd.GetPathName(),m_VorlagenVerz);
	UpdateData(FALSE);	
}
