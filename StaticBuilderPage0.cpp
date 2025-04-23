#include "stdafx.h"
#include "istool.h"
#include "StaticBuilderPage1.h"
#include ".\staticbuilderpage0.h"
#include ".\staticbuildersheet.h"
#include "istooldoc.h"
#include "util.h"
#include "staticbuilder.h"

IMPLEMENT_DYNAMIC(CStaticBuilderPage0, CPropertyPage)
CStaticBuilderPage0::CStaticBuilderPage0(void):CPropertyPage(CStaticBuilderPage0::IDD)
, m_url_rewrite(FALSE)
, m_mode_static(FALSE)
, m_htaccess_text(_T(""))
, m_autosbuild(false)
, m_convert_not_to_lc(FALSE)
, m_linkliste(false)
, m_split_linklist(FALSE)
, m_split_linklist_value(3)
{
}

CStaticBuilderPage0::~CStaticBuilderPage0(void)
{
}

void CStaticBuilderPage0::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_URL_REWRITE, m_url_rewrite);
	DDX_Check(pDX, IDC_MODE_STATIC, m_mode_static);
	DDX_Text(pDX, HTACCESSTEXT, m_htaccess_text);
	DDX_Check(pDX, IDC_AUTOSBUILD, m_autosbuild);
	DDX_Check(pDX, IDC_CONV_NOT_TO_LC, m_convert_not_to_lc);
	DDX_Check(pDX, IDC_SBUILD_LINKLISTE, m_linkliste);
	DDX_Check(pDX, IDC_SPLIT_LINKLIST, m_split_linklist);
	DDX_CBIndex(pDX, IDC_SPLIT_LINKLIST_COMBO, m_split_linklist_value);
	DDX_Control(pDX, IDC_SPLIT_LINKLIST_COMBO, m_cSplitLinkListCombo);
}


BEGIN_MESSAGE_MAP(CStaticBuilderPage0, CPropertyPage)
	ON_BN_CLICKED(IDC_MODE_STATIC, OnBnClickedModeStatic)
	ON_BN_CLICKED(IDC_URL_REWRITE, OnBnClickedUrlRewrite)
	ON_BN_CLICKED(IDC_SPLIT_LINKLIST, OnBnClickedSplitLinklist)
	ON_BN_CLICKED(IDC_SBUILD_LINKLISTE, OnBnClickedSbuildLinkliste)
	ON_CBN_SELCHANGE(IDC_SPLIT_LINKLIST_COMBO, OnCbnSelchangeSplitLinklistCombo)
END_MESSAGE_MAP()


// CStaticBuilderPage1-Meldungshandler

BOOL CStaticBuilderPage0::OnKillActive()
{
	return CPropertyPage::OnKillActive();
}

BOOL CStaticBuilderPage0::OnSetActive()
{
	return CPropertyPage::OnSetActive();
}

BOOL CStaticBuilderPage0::OnInitDialog()
{
	CPropertyPage::OnInitDialog();
	
	if (m_url_rewrite) {
		m_mode_static = false;
	} else {
		m_mode_static =  true;
	}

	CString CgiOnServer = pISTOOLDOC->m_shop.CgiOnServer;
	CStaticBuilderSheet* pparent = (CStaticBuilderSheet*) GetParent();
	CString m_verzeichnis = pparent->m_page1.m_verzeichnis;

	if (CUtil::IsStaticBuilderMDRegistered()) {
		m_htaccess_text = "";

		// Für alle alle Händler ausgeben (sofern angegeben)
		POSITION pos = pISTOOLDOC->myhaendlerlist.GetHeadPosition();
		while (pos) {
			CHaendlerData* p = pISTOOLDOC->myhaendlerlist.GetAt(pos);

			CString hid = p->Gethid();
			CString staticdir = p->GetDatabyName("XSTATICDIR");
			CString domain = p->GetDatabyName("XDOMAIN");
			if ((staticdir != "") && (domain != "")) {

				CString server = domain;
				CString regexserver = server;

				// Protokoll entfernen
				regexserver.Replace("https://", "");
				regexserver.Replace("http://", "");

				regexserver.Replace("www.", "(www.)?");
				regexserver.Replace(".", "\\.");

				m_htaccess_text +=
					(CString) "### falls nicht schon in der Datei vorhanden Kommentar entfernen\r\n" +
					(CString) "### RewriteEngine On\r\n" +
					(CString) "### RewriteBase / \r\n\r\n" +
					(CString) "\r\n### Static Builder MRW MD - " + server + " (" + hid + ") ###\r\n\r\n" +
					(CString) "RewriteCond %{HTTP_HOST} " + regexserver + "\r\n" +
					(CString) "RewriteCond %{REQUEST_URI} =/\r\n" +
					(CString) "RewriteRule ^ /" +  staticdir + "/\r\n\r\n" +

					(CString) "RewriteCond %{HTTP_HOST} " + regexserver + "\r\n" +
					(CString) "RewriteCond %{REQUEST_URI} ^/" +  staticdir + "/$ \r\n" +
					(CString) "RewriteRule ^ " + CgiOnServer + "/iboshop.cgi?show0 [L]\r\n\r\n" +

					(CString) "RewriteCond %{HTTP_HOST} " + regexserver + "\r\n" +
					(CString) "RewriteCond %{REQUEST_URI} ^/" +  staticdir + "\r\n" +
					(CString) "RewriteCond %{REQUEST_URI} !/linkliste[0-9]*\\.html$\r\n" +
					(CString) "RewriteRule ^" +  staticdir + "/(.*html)$ " + CgiOnServer + "/iboshop.cgi?showstatic=$1 [L]\r\n\r\n" +
		
					(CString) "## fuer adsource oder andere angehaengte Variablen\r\n" +
					(CString) "RewriteCond %{HTTP_HOST} " + regexserver + "\r\n" +
					(CString) "RewriteCond %{REQUEST_URI} ^/" +  staticdir + "\r\n" +
					(CString) "RewriteRule ^" +  staticdir + "/(.*html),(.*)$ " + CgiOnServer + "/iboshop.cgi?showstatic=$1,$2 [L]\r\n" + 
					(CString) "\r\n### Static Builder MRW MD - " + server + " (" + hid + ") - Ende ###\r\n\r\n\r\n";				
			}

			pISTOOLDOC->myhaendlerlist.GetNext(pos);
		}

	} else {

		CString server = pISTOOLDOC->m_shop.WebServer;
		CString regexserver = server;

		// Protokoll entfernen
		regexserver.Replace("https://", "");
		regexserver.Replace("http://", "");

		regexserver.Replace("www.", "(www.)?");
		regexserver.Replace(".", "\\.");

		m_htaccess_text=
			(CString) "### falls nicht schon in der Datei vorhanden Kommentar entfernen\r\n" +
			(CString) "### RewriteEngine On\r\n" +
			(CString) "### RewriteBase / \r\n\r\n" +
			(CString) "### Static Builder MRW ###\r\n\r\n" +
			(CString) "RewriteCond %{HTTP_HOST} " + regexserver + "\r\n" +
			(CString) "RewriteCond %{REQUEST_URI} =/\r\n" +
			(CString) "RewriteRule ^ /" +  m_verzeichnis + "/\r\n\r\n" +

			(CString) "RewriteCond %{HTTP_HOST} " + regexserver + "\r\n" +
			(CString) "RewriteCond %{REQUEST_URI} ^/" +  m_verzeichnis + "/$ \r\n" +
			(CString) "RewriteRule ^ " + CgiOnServer + "/iboshop.cgi?show0 [L]\r\n\r\n" +

			(CString) "RewriteCond %{HTTP_HOST} " + regexserver + "\r\n" +
			(CString) "RewriteCond %{REQUEST_URI} ^/" +  m_verzeichnis + "\r\n" +
			(CString) "RewriteCond %{REQUEST_URI} !/linkliste[0-9]*\\.html$\r\n" +
			(CString) "RewriteRule ^" +  m_verzeichnis + "/(.*html)$ " + CgiOnServer + "/iboshop.cgi?showstatic=$1 [L]\r\n\r\n" +
		
			(CString) "## fuer adsource oder andere angehaengte Variablen\r\n" +
			(CString) "RewriteCond %{HTTP_HOST} " + regexserver + "\r\n" +
			(CString) "RewriteCond %{REQUEST_URI} ^/" +  m_verzeichnis + "\r\n" +
			(CString) "RewriteRule ^" +  m_verzeichnis + "/(.*html),(.*)$ " + CgiOnServer + "/iboshop.cgi?showstatic=$1,$2 [L]\r\n" + 
			(CString) "\r\n### Static Builder MRW - Ende ###\r\n";

	}

	if (m_linkliste == false)
	{
		CWnd* pwnd = GetDlgItem(IDC_SPLIT_LINKLIST);
		pwnd->EnableWindow(false);
		m_cSplitLinkListCombo.EnableWindow(true);
	}
	else
	{
		CWnd* pwnd = GetDlgItem(IDC_SPLIT_LINKLIST);
		pwnd->EnableWindow(true);
		m_cSplitLinkListCombo.EnableWindow(true);
	}

	if (m_split_linklist == false){
		m_cSplitLinkListCombo.EnableWindow(false);
	}
	else
	{
		m_cSplitLinkListCombo.EnableWindow(true);
	}

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}


void CStaticBuilderPage0::OnOK()
{
	CPropertyPage::OnOK();
}


void CStaticBuilderPage0::OnBnClickedModeStatic()
{
	UpdateData();
	if (m_mode_static) {
		m_url_rewrite = false;
	} else {
		m_url_rewrite = true;
	}
	UpdateData(false);
}

void CStaticBuilderPage0::OnBnClickedUrlRewrite()
{
	UpdateData();
	if (m_url_rewrite) {
		m_mode_static = false;
	} else {
		m_mode_static = true;
	}
	UpdateData(false);
}


void CStaticBuilderPage0::OnBnClickedSplitLinklist()
{

	if (IsDlgButtonChecked(IDC_SPLIT_LINKLIST) == BST_CHECKED){
		CWnd* pwnd = GetDlgItem(IDC_SPLIT_LINKLIST_COMBO);
		pwnd->EnableWindow(true);
	}
	else
	{
		CWnd* pwnd = GetDlgItem(IDC_SPLIT_LINKLIST_COMBO);
		pwnd->EnableWindow(false);
	}
}
void CStaticBuilderPage0::OnBnClickedSbuildLinkliste()
{
	if (IsDlgButtonChecked(IDC_SBUILD_LINKLISTE) == BST_CHECKED)
	{
		CWnd* pwnd = GetDlgItem(IDC_SPLIT_LINKLIST);
		pwnd->EnableWindow(true);
		
	}
	else
	{
		CWnd* pwnd = GetDlgItem(IDC_SPLIT_LINKLIST);
		CheckDlgButton(IDC_SPLIT_LINKLIST, 0);
		pwnd->EnableWindow(false);
		m_cSplitLinkListCombo.EnableWindow(false);
		
	}
}




void CStaticBuilderPage0::OnCbnSelchangeSplitLinklistCombo()
{
	int sel = m_cSplitLinkListCombo.GetCurSel();
	CString s_sel;
	m_cSplitLinkListCombo.GetLBText(sel, s_sel);
	m_split_linklist_string = s_sel;
}

