// SendMailDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SendMailDlg.h"
#include "FileDialogs.h"
#include "IstoolDoc.h"
#include ".\sendmaildlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSendMailDlg 


CSendMailDlg::CSendMailDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSendMailDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSendMailDlg)
	m_template = _T("");
	m_anzahl_empf = 0;
	m_from = _T("");
	m_subject = _T("");
	m_saveexit = TRUE;
	//}}AFX_DATA_INIT
	m_pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
}

void CSendMailDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSendMailDlg)
	DDX_Text(pDX, IDC_ANZAHL_EMPF, m_anzahl_empf);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_FROM, m_fromcombo);
	DDX_Control(pDX, IDC_SUBJECT, m_subjectcombo);
	DDX_Control(pDX, IDC_TEMPLATE, m_templatecombo);
}


BEGIN_MESSAGE_MAP(CSendMailDlg, CDialog)
	//{{AFX_MSG_MAP(CSendMailDlg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_ADD1, OnBnClickedAdd1)
	ON_BN_CLICKED(IDC_ADD2, OnBnClickedAdd2)
	ON_BN_CLICKED(IDC_ADD3, OnBnClickedAdd3)
	ON_BN_CLICKED(IDC_DEL1, OnBnClickedDel1)
	ON_BN_CLICKED(IDC_DEL2, OnBnClickedDel2)
	ON_BN_CLICKED(IDC_DEL3, OnBnClickedDel3)
	ON_BN_CLICKED(IDSAVEEXIT, OnBnClickedSaveexit)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSendMailDlg 

#define DELIM "::"
// die Variablem m_subject, m_template und m_from enthalten eine Liste  von Werten, die
// mit DELIM getrennt sind.
// der aktuell benutzte Wert steht in i_template etc. 

void CSendMailDlg::OnOK() 
{
	CString txt;
	m_templatecombo.GetWindowText(txt);
	i_template = txt;
	m_subjectcombo.GetWindowText(txt);
	i_subject = txt;
	m_fromcombo.GetWindowText(txt);
	i_from = txt;
	if (!(i_from.GetLength() && i_subject.GetLength() && i_template.GetLength())) {
		AfxMessageBox("Bitte füllen Sie alle Felder aus !",MB_ICONEXCLAMATION|MB_OK);
		return;
	}
	m_saveexit = FALSE; 
	CDialog::OnOK();
}


void CSendMailDlg::OnVorlAusw() 
{
	CString m_VorlagenVerz;
	CString txt;

	UpdateData();
	CFileDialogs fd;
	m_VorlagenVerz = m_pdoc->m_shop.m_Catalog;

	fd.DoDlgHTML(m_VorlagenVerz,&txt);
	m_templatecombo.SetWindowText(txt);
	UpdateData(FALSE);

	OnBnClickedAdd3(); //eintragen
}

BOOL CSendMailDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	zuord.LoadBitmap(IDB_ZUWEISEN);
	loesch.LoadBitmap(IDB_LOESCHEN);

	((CButton*) GetDlgItem(IDC_ADD1))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_ADD2))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_ADD3))->SetBitmap(HBITMAP(zuord));
	((CButton*) GetDlgItem(IDC_DEL1))->SetBitmap(HBITMAP(loesch));
	((CButton*) GetDlgItem(IDC_DEL2))->SetBitmap(HBITMAP(loesch));
	((CButton*) GetDlgItem(IDC_DEL3))->SetBitmap(HBITMAP(loesch));


	CString res;
	int index = 0;
	int curPos = 0;

	res = m_from.Tokenize(DELIM,curPos);
	while (res != "")
	{
		m_fromcombo.InsertString(index,res);
		res = m_from.Tokenize(DELIM,curPos);
		++index;
	}

	index = 0;
	curPos = 0;
	res = m_subject.Tokenize(DELIM,curPos);
	while (res != "")
	{
		m_subjectcombo.InsertString(index,res);
		res = m_subject.Tokenize(DELIM,curPos);
		++index;
	}

	index = 0;
	curPos = 0;
	res = m_template.Tokenize(DELIM,curPos);
	while (res != "")
	{
		m_templatecombo.InsertString(index,res);
		res = m_template.Tokenize(DELIM,curPos);
		++index;
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CSendMailDlg::OnBnClickedAdd1()
{
	CString txt;
	m_fromcombo.GetWindowText(txt);
	if (txt.GetLength() <= 1) return;
	m_fromcombo.InsertString(0,txt);
	m_from =  txt  + DELIM + m_from;
}

void CSendMailDlg::OnBnClickedAdd2()
{
	CString txt;
	m_subjectcombo.GetWindowText(txt);
	if (txt.GetLength() <= 1) return;
	m_subjectcombo.InsertString(0,txt);
	m_subject =  txt  + DELIM + m_subject;
}

void CSendMailDlg::OnBnClickedAdd3()
{
	CString txt;
	m_templatecombo.GetWindowText(txt);
	if (txt.GetLength() <= 1) return;
	m_templatecombo.InsertString(0,txt);
	m_template =  txt  + DELIM + m_template;

}

void CSendMailDlg::OnBnClickedDel1()
{
	CString txt;
	int index = m_fromcombo.GetCurSel();
	m_fromcombo.GetWindowText(txt);
	m_from.Replace(txt + DELIM,""); // entfernen
	m_fromcombo.DeleteString(index);
}

void CSendMailDlg::OnBnClickedDel2()
{
	CString txt;
	int index = m_subjectcombo.GetCurSel();
	m_subjectcombo.GetWindowText(txt);
	m_subject.Replace(txt + DELIM,""); // entfernen
	m_subjectcombo.DeleteString(index);
}

void CSendMailDlg::OnBnClickedDel3()
{
	CString txt;
	int index = m_templatecombo.GetCurSel();
	m_templatecombo.GetWindowText(txt);
	m_template.Replace(txt + DELIM,""); // entfernen
	m_templatecombo.DeleteString(index);
}

void CSendMailDlg::OnBnClickedSaveexit()
{
	m_saveexit =  TRUE;
	OnOK();
}
