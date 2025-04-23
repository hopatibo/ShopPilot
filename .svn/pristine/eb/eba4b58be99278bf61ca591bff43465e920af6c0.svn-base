// PageDlgSub.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "PageDlgSub_wk.h"
#include "Util.h"
#include "FileDialogs.h"

#include "CatObj.h"
#include "IstoolDoc.h"
#include ".\pagedlgsub_wk.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPageDlg dialog


CPageDlgSub_wk::CPageDlgSub_wk(CPage* p,CIstoolDoc* d,int subcatid /*=-1*/, int myID, CWnd* pParent /*=NULL*/)
	: CResizeDialog(myID, pParent)

{
	myIDD = myID;
	page = p;
	mydoc = d;
	m_iSubcatid = subcatid;

	//{{AFX_DATA_INIT(CPageDlgSub_wk)
	m_template = _T("");
	m_template2 = _T("");
	//}}AFX_DATA_INIT
}


void CPageDlgSub_wk::OnOK() 
{
	CUtil::WindowPosStore(this, "pagedlgsub_wk");
	CResizeDialog::OnOK();
	if (-1 == m_iSubcatid) {
  		page->pageexroot->setTemplate(m_template);
		page->pageexroot->setTemplate2(m_template2);
	} else {
		CPageEx* pgex = page->pageexroot;
		while (pgex) {
			if (pgex->subcatid == m_iSubcatid) {
				pgex->setTemplate(m_template);
				pgex->setTemplate2(m_template2);
				break;
			}
			pgex = pgex->next;
		}
	}
  	
}

void CPageDlgSub_wk::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPageDlgSub_wk)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_TEMPLATE2, m_template2);
	DDX_Text(pDX, IDC_IDNR, m_idnr);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPageDlgSub_wk, CResizeDialog)
	//{{AFX_MSG_MAP(CPageDlgSub)
		ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
		ON_BN_CLICKED(IDC_VORL_AUSW2, OnVorlAusw2)
		ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
		ON_BN_CLICKED(IDC_EDITVORLAGE2, OnEditvorlage2)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CPageDlgSub 

BOOL CPageDlgSub_wk::OnInitDialog() {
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
	// Btns
	SetResize(IDC_EDITVORLAGE, SZ_HORREPOS(1));
	SetResize(IDC_EDITVORLAGE2, SZ_HORREPOS(1));
	SetResize(IDC_VORL_AUSW, SZ_HORREPOS(1));
	SetResize(IDC_VORL_AUSW2, SZ_HORREPOS(1));
	SetResize(IDOK, SZ_HORREPOS(1));
	SetResize(IDCANCEL, SZ_HORREPOS(1));
	// Info-Texte
	//SetResize(IDC_STATIC_INFO1, CRealRect(0,1,1,1));

	CUtil::WindowPosRestore(this, "pagedlgsub_wk");

	m_idnr = page->GetIdNr();
	if (-1 == m_iSubcatid) {
  		m_template	= page->pageexroot->GetTemplate();
		m_template2 = page->pageexroot->GetTemplate2();
	} else {
		CPageEx* pgex = page->pageexroot;
		while (pgex) {
			if (pgex->subcatid == m_iSubcatid) {
				m_template	= pgex->GetTemplate();
				m_template2 = pgex->GetTemplate2();
				break;
			}
			pgex = pgex->next;
		}
	}
	UpdateData(FALSE);

	if (page->GetIntIdNr() == CPage::DPT_CART) {
		GetDlgItem(IDC_STATIC_TEMPL1)->SetWindowText("Vorlage für den Warenkorb");
		GetDlgItem(IDC_STATIC_TEMPL2)->SetWindowText("Vorlage für den Warenkorb (per Direktaufruf __wkorbanzeigen__)");
	} else if (page->GetIntIdNr() == CPage::DPT_MESSAGE) {
		GetDlgItem(IDC_STATIC_TEMPL1)->SetWindowText("Vorlage für Bestätigungsseite bei erfolgreicher Annahme der Bestellung");
		GetDlgItem(IDC_STATIC_TEMPL2)->SetWindowText("Vorlage für (Fehler) Meldungen");
	} else if (page->GetIntIdNr() == CPage::DPT_BESTELLLISTE) {
		GetDlgItem(IDC_STATIC_TEMPL1)->SetWindowText("Vorlage für Bestellliste");
		GetDlgItem(IDC_STATIC_TEMPL2)->SetWindowText("Vorlage für Bestellliste leer");
	}

	return TRUE; 
}

void CPageDlgSub_wk::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

void CPageDlgSub_wk::OnVorlAusw2() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template2);
	UpdateData(FALSE);
}

// #include <stdio.h>
// #include <process.h>
// #include <atlbase.h>


void CPageDlgSub_wk::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

void CPageDlgSub_wk::OnEditvorlage2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template2);
}

void CPageDlgSub_wk::OnClose()
{
	CUtil::WindowPosStore(this, "pagedlgsub_wk");
	CResizeDialog::OnClose();
}

void CPageDlgSub_wk::OnCancel()
{
	CUtil::WindowPosStore(this, "pagedlgsub_wk");
	CResizeDialog::OnCancel();
}
