// PageDlg.cpp : implementation file
//

#include "stdafx.h"
#include "istool.h"
#include "Util.h"
#include "FileDialogs.h"
#include "pilotini.h"

#include "CatObj.h"
#include "IstoolDoc.h"
#include <stdio.h>
#include <process.h>
#include ".\pagedlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPageDlg dialog


CPageDlg::CPageDlg(CPage* p,CIstoolDoc* d,int myID, CWnd* pParent /*=NULL*/)
	: CPropertyPage(myID)
	, m_bItemsDeleteable(p->getForcedCOType() == CCatObj::CO_FIXEDPAGE_NORMALITEMS)
	, m_seo_url(_T(""))
{
	myIDD = myID;
	page = p;
	mydoc = d;
	m_min_page_nr=0;
	m_max_page_nr=START_INFO_PAGE-1;

	//{{AFX_DATA_INIT(CPageDlg)
	m_description = _T("");
	m_picture = _T("");
	m_template = _T("");
	m_iidnr = 0;
	m_titel = _T("");
	m_icon = _T("");
	m_onlineseite = FALSE;
	//}}AFX_DATA_INIT
}


void CPageDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPageDlg)
	DDX_Control(pDX, IDC_LAYOUT, m_layout);
	DDX_Text(pDX, IDC_DESCRIPTION, m_description);
	DDX_Text(pDX, IDC_PICTURE, m_picture);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Text(pDX, IDC_IDNR,m_iidnr);
	DDV_MinMaxInt(pDX, m_iidnr,m_min_page_nr ,m_max_page_nr);
	DDX_Text(pDX, IDC_TITEL, m_titel);
	DDX_Text(pDX, IDC_PICON, m_icon);
	DDX_Check(pDX, IDC_ONLINESEITE, m_onlineseite);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_CHECK_CO_PAGEFIXED_ITEMSNORMAL, m_bItemsDeleteable);
	DDX_Text(pDX, IDC_SEO_URL, m_seo_url);
}


BEGIN_MESSAGE_MAP(CPageDlg, CPropertyPage)
	//{{AFX_MSG_MAP(CPageDlg)
	ON_BN_CLICKED(IDC_BILD_AUSW, OnBildAusw)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	ON_BN_CLICKED(IDC_EDITBILD, OnEditbild)
	ON_BN_CLICKED(IDC_ICON_AUSW, OnIconAusw)
	ON_BN_CLICKED(IDC_EDITICON, OnEditicon)
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPageDlg message handlers

void CPageDlg::OnCancel() 
{
}

void CPageDlg::OnOK() 
{
	m_idnr.Format("%d",m_iidnr);
	//  Seitennummer geändert ?
	if (m_old_idnr != m_idnr) {
		if (AfxMessageBox("Achtung: Sie haben die Seitennummer verändert.\n\
Sie müssen in diesem Fall die Datenbank neu anlegen\n\
Möchten Sie die Änderung beibehalten ?", MB_YESNO | MB_ICONQUESTION) != IDYES) return;

		// Seite schon vorhanden
		POSITION p = pISTOOLDOC->mypages.GetHeadPosition();
		while (p) {
			CPage *page = pISTOOLDOC->mypages.GetAt(p);
			if (strcmp(page->GetIdNr(),m_idnr) == 0){

				AfxMessageBox("Achtung: Seitennummer ist schon in Verwendung\n\
Wählen Sie eine andere Nummer!", MB_ICONSTOP); 
		
				return ;
			}
			pISTOOLDOC->mypages.GetNext(p);
		}

		// Seienreferenzen korrigieren
		p = pISTOOLDOC->mypages.GetHeadPosition();
		while (p) {
			CPage *page = pISTOOLDOC->mypages.GetAt(p);
			if (strcmp(page->GetPageRef(),m_old_idnr) == 0){
				page->setPageRef(m_idnr);
			}
			pISTOOLDOC->mypages.GetNext(p);
		}

		 // Referenz bei vorhandenen Artikel abgleichen
		CItem *item = page->GetItem();
		while (item) {
			item->setPageRef(m_idnr);
			item = item->GetNext();
		}	
		pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_PGID,DBX_BOTH);
	}	
	page->setDescription(m_description);
	page->setIdNr(m_idnr);
	page->setPicture(m_picture);
	page->setTemplate(m_template);
	page->SetTitel(m_titel);
	page->SetIcon(m_icon);
	page->OnlineSeite = m_onlineseite;
	page->SetSeoUrl(m_seo_url);
	if (m_bItemsDeleteable) page->setForcedCOType(CCatObj::CO_FIXEDPAGE_NORMALITEMS);
	else page->setForcedCOType(CCatObj::CO_FIXED); // == Artikel dürfen nicht gelöscht werden (default)
}

BOOL CPageDlg::OnInitDialog() {

	{ // Icon des Dialoges setzen
		CImageList tempImgList;
		tempImgList.Create(IDB_IMAGELIST,16,0,RGB(255,0,255));
		HICON hIcon = tempImgList.ExtractIcon(19);
		SetIcon(hIcon, FALSE);
	}



	if ((page->GetIntIdNr()  >= START_INFO_PAGE) && (page->GetIntIdNr()  < END_INFO_PAGE)) {
		GetDlgItem(IDC_CHECK_CO_PAGEFIXED_ITEMSNORMAL)->ShowWindow(TRUE);
	} else {
		GetDlgItem(IDC_CHECK_CO_PAGEFIXED_ITEMSNORMAL)->ShowWindow(FALSE);
	}
	

	CIstoolDoc *p_doc = pISTOOLDOC; // Disable wenn kein Satic Builder lizenziert
	if (!CUtil::LicenseGetStaticBuilder(p_doc->m_shop.WebServer,p_doc->m_shop.LicenseKey)) {
	    GetDlgItem(IDC_SEO_URL)->EnableWindow(FALSE);
	}



	GetDlgItem(IDC_ONLINESEITE)->ShowWindow(FALSE);
  	GetDlgItem(IDC_LAYOUT)->ShowWindow(FALSE);
	if (atoi(page->GetIdNr()) == 0) { //ROOT
		
		CString text;
		switch(mydoc->m_shop.ShopLayout) {
		case CShop::Layouts::LO_BOTH: text ="3-spaltig"; break;
		case CShop::Layouts::LO_LEFT: text ="2-spaltig (links)"; break;
		case CShop::Layouts::LO_RIGHT: text ="2-spaltig (rechts)"; break;
		case CShop::Layouts::LO_NONE: text ="1-spaltig";  break;
		}
		GetDlgItem(IDC_BM1)->SetWindowText(text);
		

  		GetDlgItem(IDC_PICTURE)->ShowWindow(FALSE);
  		GetDlgItem(IDC_BILD_AUSW)->ShowWindow(FALSE);
  		GetDlgItem(IDC_BILD_TEXT)->ShowWindow(FALSE);
  		GetDlgItem(IDC_EDITBILD)->ShowWindow(FALSE);
	} else {
		GetDlgItem(IDC_BM1)->ShowWindow(FALSE);
		GetDlgItem(IDC_LAYOUT_TEXT)->ShowWindow(FALSE);
	}
	m_description = page->GetDescription();
	m_idnr = page->GetIdNr();
	m_old_idnr = m_idnr; //merken
	m_iidnr = atoi(m_idnr);

	m_picture = page->GetPicture();

	m_template = page->GetTemplate();
	m_icon=page->GetIcon();
	m_titel=page->GetTitel();
	m_onlineseite = page->OnlineSeite;
	m_seo_url= page->GetSeoUrl();

	if (page->GetType() == CPage::PT_INFO) { //überschreiben erlauben
		CEdit* w = (CEdit*) GetDlgItem(IDC_IDNR);
		w->EnableWindow(TRUE);
		w->SetReadOnly(FALSE);
		m_min_page_nr = START_INFO_PAGE;
		m_max_page_nr = END_INFO_PAGE-1;
	}



	UpdateData(FALSE);
	
	return TRUE; 
}


void CPageDlg::OnBildAusw()
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_picture);
	UpdateData(FALSE);
}

void CPageDlg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

void CPageDlg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
}

void CPageDlg::OnEditbild() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_picture);
	
}

void CPageDlg::OnIconAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_icon);
	UpdateData(FALSE);
}

void CPageDlg::OnEditicon() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_icon);
	
}

void CPageDlg::OnClose()
{
}

