// PageDlgSub.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "PageDlgSub_wk.h"
#include "Util.h"
#include "FileDialogs.h"

#include "CatObj.h"
#include "IstoolDoc.h"
#include ".\pagedlgsub_3P.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPageDlg dialog


CPageDlgSub_3P::CPageDlgSub_3P(CPage* p,CIstoolDoc* d,int subcatid /*=-1*/, int myID, CWnd* pParent /*=NULL*/)
	: CResizeDialog(myID, pParent)

{
	myIDD = myID;
	page = p;
	mydoc = d;
	m_iSubcatid = subcatid;

	//{{AFX_DATA_INIT(CPageDlgSub_3P)
	m_template = _T("");
	m_template2 = _T("");
	m_template3 = _T("");
	//}}AFX_DATA_INIT
}


void CPageDlgSub_3P::OnOK() 
{
	CUtil::WindowPosStore(this, "pagedlgsub_3p");
	CResizeDialog::OnOK();
	if (-1 == m_iSubcatid) {
  		page->pageexroot->setTemplate(m_template);
		page->pageexroot->setTemplate2(m_template2);
		page->pageexroot->setTemplate3(m_template3);
	} else {
		CPageEx* pgex = page->pageexroot;
		while (pgex) {
			if (pgex->subcatid == m_iSubcatid) {
				pgex->setTemplate(m_template);
				pgex->setTemplate2(m_template2);
				pgex->setTemplate3(m_template3);
				break;
			}
			pgex = pgex->next;
		}
	}
  	
}

void CPageDlgSub_3P::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPageDlgSub_3P)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_TEMPLATE2, m_template2);
	DDX_Text(pDX, IDC_TEMPLATE3, m_template3);
	DDX_Text(pDX, IDC_IDNR, m_idnr);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPageDlgSub_3P, CResizeDialog)
	//{{AFX_MSG_MAP(CPageDlgSub_3P)
		ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
		ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
		ON_BN_CLICKED(IDC_VORL_AUSW3, OnVorlAusw3)
		ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
		ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
		ON_BN_CLICKED(IDC_EDITVORLAGE3, OnEditvorlage3)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CPageDlgSub 

BOOL CPageDlgSub_3P::OnInitDialog() {
	CResizeDialog::OnInitDialog();

	{ // Icon des Dialoges setzen
		CImageList tempImgList;
		tempImgList.Create(IDB_IMAGELIST,16,0,RGB(255,0,255));
		HICON hIcon = tempImgList.ExtractIcon(19);
		SetIcon(hIcon, FALSE);
	}

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition

	// Multiline
	// Eingabefelder
	SetResize(IDC_TEMPLATE, SZ_HORRESIZE(1));
	SetResize(IDC_TEMPLATE2, SZ_HORRESIZE(1));
	SetResize(IDC_TEMPLATE3, SZ_HORRESIZE(1));
	// Btns
	SetResize(IDC_EDITVORLAGE, SZ_HORREPOS(1));
	SetResize(IDC_EDITVORLAGE2, SZ_HORREPOS(1));
	SetResize(IDC_EDITVORLAGE3, SZ_HORREPOS(1));
	SetResize(IDC_VORL_AUSW, SZ_HORREPOS(1));
	SetResize(IDC_VORL_AUSW2, SZ_HORREPOS(1));
	SetResize(IDC_VORL_AUSW3, SZ_HORREPOS(1));
	SetResize(IDOK, SZ_HORREPOS(1));
	SetResize(IDCANCEL, SZ_HORREPOS(1));
	// Info-Texte
	//SetResize(IDC_STATIC_INFO1, CRealRect(0,1,1,1));

	CUtil::WindowPosRestore(this, "pagedlgsub_3p");

	m_idnr = page->GetIdNr();
	if (-1 == m_iSubcatid) {
  		m_template	= page->pageexroot->GetTemplate();
		m_template2 = page->pageexroot->GetTemplate2();
		m_template3 = page->pageexroot->GetTemplate3();
	} else {
		CPageEx* pgex = page->pageexroot;
		while (pgex) {
			if (pgex->subcatid == m_iSubcatid) {
				m_template	= pgex->GetTemplate();
				m_template2 = pgex->GetTemplate2();
				m_template3 = pgex->GetTemplate3();
				break;
			}
			pgex = pgex->next;
		}
	}
	UpdateData(FALSE);

	if (page->GetIntIdNr() == CPage::DPT_SEARCH) {
		// Suche
		GetDlgItem(IDC_STATIC_TEMPL1)->SetWindowText("Vorlage für Suchergebnisse");
		GetDlgItem(IDC_STATIC_TEMPL2)->SetWindowText("Vorlage für 'nichts gefunden'");
		GetDlgItem(IDC_STATIC_TEMPL3)->SetWindowText("Vorlage für ASN");
	}

	if (page->GetIntIdNr() == CPage::DPT_ALTER_ORDER) {
		// Alternativer Bestellablauf
		GetDlgItem(IDC_STATIC_TEMPL1)->SetWindowText("Vorlage für Schritt 1 (Bestelloptionen)");
		GetDlgItem(IDC_STATIC_TEMPL2)->SetWindowText("Vorlage für Schritt 2 (Bestellformular)");
		GetDlgItem(IDC_STATIC_TEMPL3)->SetWindowText("Vorlage für Schritt 4 (Zusammenfassung)");
	}

	return TRUE; 
}

void CPageDlgSub_3P::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

void CPageDlgSub_3P::OnVorlAusw2() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template2);
	UpdateData(FALSE);
}

void CPageDlgSub_3P::OnVorlAusw3() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template3);
	UpdateData(FALSE);
}

// #include <stdio.h>
// #include <process.h>
// #include <atlbase.h>


void CPageDlgSub_3P::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

void CPageDlgSub_3P::OnEditvorlage2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template2);
}

void CPageDlgSub_3P::OnEditvorlage3() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template3);
}

void CPageDlgSub_3P::OnClose()
{
	CUtil::WindowPosStore(this, "pagedlgsub_3p");
	CResizeDialog::OnClose();
}

void CPageDlgSub_3P::OnCancel()
{
	CUtil::WindowPosStore(this, "pagedlgsub_3p");
	CResizeDialog::OnCancel();
}
