// PageNew.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "PageNew.h"
#include "Util.h"
#include "FileDialogs.h"
#include "CatObj.h"
#include ".\pagenew.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CPageNew 


CPageNew::CPageNew(CPage* p,int myID, CWnd* pParent /*=NULL*/)
: CResizeDialog(myID, pParent) , m_title(_T(""))
{
	myIDD = myID;
	page = p;
	m_bCreateCatOnProdPage = FALSE;
	m_bCreateCatOnProdPage_SetDefaultTemplForParent = FALSE;
	//{{AFX_DATA_INIT(CPageNew)
	m_description = _T("");
	m_picture = _T("");
	m_template = _T("");
	m_idnr = _T("");
	m_anordnung = 0;
	//}}AFX_DATA_INIT
}


void CPageNew::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPageNew)
	DDX_Text(pDX, IDC_DESCRIPTION, m_description);
	DDX_Text(pDX, IDC_PICTURE, m_picture);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_IDNR, m_idnr);
	DDX_Radio(pDX, IDC_ANORDNUNG, m_anordnung);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_EDIT_TITLE, m_title);
}


BEGIN_MESSAGE_MAP(CPageNew, CResizeDialog)
	//{{AFX_MSG_MAP(CPageNew)
	ON_BN_CLICKED(IDC_BILD_AUSW, OnBildAusw)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPageNew message handlers

void CPageNew::OnOK() 
{
	UpdateData();
	if (m_anordnung && m_bCreateCatOnProdPage && (myIDD == IDD_SEITENEU)) {
		int res = AfxMessageBox("Sie sind dabei eine Kategorie unterhalb einer Produktseite anzulegen.\n\n\
Die Produktseite wird dadurch in eine Verzeichnisseite umgewandelt.\n\
Soll die Vorlage der Produktseite hierbei auf die Standardvorlage für\n\
Verzeichnisseiten (" + CPage::def_temp_verz + ") gesetzt werden?\n\n\
Wählen Sie nein, wenn Sie die Vorlage später selbst ändern möchten.", MB_YESNOCANCEL);
		//def_temp_produ
		
		if (res == IDCANCEL) {
			return;				  
		} else if (res == IDYES) {
			// Vorlage ändern
			m_bCreateCatOnProdPage_SetDefaultTemplForParent = TRUE;
		} else {
			// Vorlage NICHT ändern
			m_bCreateCatOnProdPage_SetDefaultTemplForParent = FALSE;
		}
	}
	
	CUtil::WindowPosStore(this, "pagenew");
	CResizeDialog::OnOK();

	

    page->setDescription(m_description);
	page->setIdNr(m_idnr);
	page->setPicture(m_picture);
	page->setTemplate(m_template);
	page->SetTitel(m_title);
	if (myIDD==IDD_SEITENEU) { //HACK!
		page->SetParent((CPage*)m_anordnung);
	}
}

BOOL CPageNew::OnInitDialog() {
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
	SetResize(IDC_DESCRIPTION, SZ_RESIZE(1));
	// Eingabefelder
	SetResize(IDC_EDIT_TITLE, SZ_HORRESIZE(1));
	SetResize(IDC_TEMPLATE, SZ_HORRESIZE(1));
	SetResize(IDC_PICTURE, SZ_HORRESIZE(1));
	// Btns
	SetResize(IDC_BILD_AUSW, SZ_HORREPOS(1));
	SetResize(IDC_VORL_AUSW, SZ_HORREPOS(1));
	SetResize(IDOK, SZ_HORREPOS(1));
	SetResize(IDCANCEL, SZ_HORREPOS(1));

	CUtil::WindowPosRestore(this, "pagenew");

	m_description = page->GetDescription();
	m_idnr = page->GetIdNr();
	m_picture = page->GetPicture();
	m_template = page->GetTemplate();
	m_title = page->GetTitel();
	if (myIDD==IDD_SEITEROOT) {
		m_description = "Eingangsseite MyShop";
		m_idnr = "0";
		m_picture = "";
  	    m_anordnung = 1;	
	} else {
  	    GetDlgItem(IDC_ANORDNUNG)->EnableWindow(FALSE);
	    GetDlgItem(IDC_RADIO5)->EnableWindow(FALSE);
		if (myIDD==IDD_SEITENEU) {
			if (page->GetType() == CPage::PT_PRODU) { //Artikel
				m_bCreateCatOnProdPage = TRUE;
			}
  	  		GetDlgItem(IDC_ANORDNUNG)->EnableWindow(TRUE);
			GetDlgItem(IDC_RADIO5)->EnableWindow(TRUE);
 			m_anordnung = 1;	
		} else { // else Eigenschaften



		}
	}
	UpdateData(FALSE);
	this->RedrawWindow();
	return TRUE; 
}

void CPageNew::OnBildAusw()
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_picture);
	UpdateData(FALSE);
}

void CPageNew::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}


void CPageNew::OnCancel()
{
	CUtil::WindowPosStore(this, "pagenew");
	CResizeDialog::OnCancel();
}

void CPageNew::OnClose()
{
	CUtil::WindowPosStore(this, "pagenew");
	CResizeDialog::OnClose();
}
