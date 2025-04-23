// PageDlgSub.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "PageDlgSub.h"
#include "Util.h"
#include "FileDialogs.h"

#include "CatObj.h"
#include "IstoolDoc.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPageDlg dialog


CPageDlgSub::CPageDlgSub(CPage* p,CIstoolDoc* d,int subcatid /*=-1*/, int myID, CWnd* pParent /*=NULL*/)
	: CPropertyPage(myID)
{
	myIDD = myID;
	page = p;
	mydoc = d;
	m_iSubcatid = subcatid;

	//{{AFX_DATA_INIT(CPageDlgSub)
	m_template = _T("");
	m_descr = _T("");
	m_title = _T("");
	//}}AFX_DATA_INIT
}


void CPageDlgSub::OnOK() 
{
	CUtil::WindowPosStore(this, "pagedlgsub");
	if (-1 == m_iSubcatid) {
  		page->pageexroot->setTemplate(m_template);
  		page->pageexroot->setTitle(m_title);
  		page->pageexroot->setDescription(m_descr);
	} else {
		CPageEx* pgex = page->pageexroot;
		while (pgex) {
			if (pgex->subcatid == m_iSubcatid) {
				pgex->setTemplate(m_template);
  				pgex->setTitle(m_title);
  				pgex->setDescription(m_descr);
				break;
			}
			pgex = pgex->next;
		}
	}
}

void CPageDlgSub::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPageDlgSub)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_IDNR, m_idnr);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_DESCRIPTION,m_descr);
	DDX_Text(pDX, IDC_TITEL,m_title);
}


BEGIN_MESSAGE_MAP(CPageDlgSub, CPropertyPage)
	//{{AFX_MSG_MAP(CPageDlgSub)
		ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
		ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
		// HINWEIS: Der Klassen-Assistent fügt hier Zuordnungsmakros für Nachrichten ein
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CPageDlgSub 

BOOL CPageDlgSub::OnInitDialog() {

	{ // Icon des Dialoges setzen
		CImageList tempImgList;
		tempImgList.Create(IDB_IMAGELIST,16,0,RGB(255,0,255));
		HICON hIcon = tempImgList.ExtractIcon(19);
		SetIcon(hIcon, FALSE);
	}


	m_idnr	= page->GetIdNr();
	if (-1 == m_iSubcatid) {
  		m_template	= page->pageexroot->GetTemplate();
		m_descr		= page->pageexroot->Description;
		m_title		= page->pageexroot->Title;
	} else {
		CPageEx* pgex = page->pageexroot;
		while (pgex) {
			if (pgex->subcatid == m_iSubcatid) {
				m_template	= pgex->GetTemplate();
				m_descr		= pgex->Description;
				m_title		= pgex->Title;
				break;
			}
			pgex = pgex->next;
		}
	}


	UpdateData(FALSE);
	return TRUE; 
}

void CPageDlgSub::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

//#include <stdio.h>
//#include <process.h>
// #include <atlbase.h>


void CPageDlgSub::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}


void CPageDlgSub::OnClose()
{
	CUtil::WindowPosStore(this, "pagedlgsub");
}