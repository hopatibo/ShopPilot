// MyPropertyPage1.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "resource.h"
#include "DirDialog.h"
#include "CatObj.h"
#include "ImportDlg.h"
#include "Util.h"
#include "MyPropertyPage1.h"
#include "IstoolDoc.h"
#include "StyleTempl.h"
#include "doimport.h"
#include "FileDialogs.h"
#include "webindexdlg.h"
#include "NewShop_Erw2.h"
#include ".\mypropertypage1.h"
#include "chooseshopdesign.h"
#include "modulverwaltung.h"
#include "modulutil.h"


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CNewShopP1, CPropertyPage)
IMPLEMENT_DYNCREATE(CNewShopP2, CPropertyPage)
IMPLEMENT_DYNCREATE(CNewShopP3, CPropertyPage)
IMPLEMENT_DYNCREATE(CNewShopP3b, CPropertyPage)
IMPLEMENT_DYNCREATE(CNewShopP5, CPropertyPage)
IMPLEMENT_DYNCREATE(CNewShopP6, CPropertyPage)


/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CNewShopP1
CNewShopP1::CNewShopP1(ShopWizzard* sw,int IDCaption) : CPropertyPage(CNewShopP1::IDD, IDCaption)
{
	//{{AFX_DATA_INIT(CNewShopP1)
	
	//}}AFX_DATA_INIT
	selected_layout = -1;
	shopwizzard = sw;
	bitBOTH.LoadBitmap(IDB_LAYOUT_BOTH);
	bitLEFT.LoadBitmap(IDB_LAYOUT_LEFT);
	bitRIGHT.LoadBitmap(IDB_LAYOUT_RIGHT);
	bitNONE.LoadBitmap(IDB_LAYOUT_NONE);

}

CNewShopP1::~CNewShopP1()
{
}

void CNewShopP1::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewShopP1)
	DDX_Text(pDX, IDC_VORLAGENVERZ, m_VorlagenVerz);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNewShopP1, CPropertyPage)
	//{{AFX_MSG_MAP(CNewShopP1)
	ON_BN_CLICKED(IDC_DIRBUTTON, OnDirbutton)
	ON_BN_CLICKED(IDC_CHECK1, OnCheck1)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_RADIO1, OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_RADIO2, OnBnClickedRadio2)
	ON_BN_CLICKED(IDC_RADIO3, OnBnClickedRadio3)
	ON_BN_CLICKED(IDC_RADIO4, OnBnClickedRadio4)
	ON_BN_CLICKED(IDC_BTN_HINWEISE, OnBnClickedBtnHinweise)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
END_MESSAGE_MAP()

void CNewShopP1::OnDirbutton() 
{
	CDirDialog dirdia("Projektverzeichnis auswählen", TRUE);
	if (dirdia.DoBrowse()){
		m_VorlagenVerz = dirdia.m_strPath;
		UpdateData(FALSE);
	}
}

BOOL CNewShopP1::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();

	((CButton*)GetDlgItem(IDC_RADIO1))->SetCheck(1);
	OnBnClickedRadio1();
	CEdit *pEdit = (CEdit*)GetDlgItem(IDC_VORLAGENVERZ);
	pEdit->SetReadOnly();
	// Standard: ehem. Basic-Layout
	selected_layout = 2;
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

BOOL CNewShopP1::OnSetActive() 
{
	shopwizzard->ps->SetWizardButtons(PSWIZB_NEXT);
	return CPropertyPage::OnSetActive();
}


LRESULT CNewShopP1::OnWizardNext() 
{
	UpdateData();

	if (m_VorlagenVerz.Find(":\\",0) == -1){
		AfxMessageBox("Tragen Sie bitte einen absoluten Pfad ein");
		return -1;
	}
	

	if (selected_layout == -1) { 
		AfxMessageBox((CString)"Sie haben keine Bildschirmaufteilung gewählt.\n" +
		              (CString)"Bitte wählen Sie den gewünschten Typ aus.");
		return -1; 
	}
 
	if (m_VorlagenVerz.GetLength() == 0) {
		AfxMessageBox((CString)"Sie haben kein Projektverzeichnis angegeben\n" +
		              (CString)"Bitte geben Sie jetzt das gewünschte Verzeichnis an.");
		return -1;
	}

	CString actdir; 
	if (_getcwd( actdir.GetBuffer(_MAX_PATH), _MAX_PATH )) {
		if (_chdir(m_VorlagenVerz)  == NULL) {
			// alles ok Verzeichnis existiert
			// _chdir(actdir);
		} else {
			int ret = AfxMessageBox((CString)"Das angegebene Verzeichnis existiert nicht.\n" +
		          (CString)"Soll es neu angelegt werden ?",MB_YESNO);
			if (ret == IDYES) {
				if(_mkdir(m_VorlagenVerz)!=NULL) {
				  AfxMessageBox((CString)"Kann das Verzeichnis nicht anlegen.\n" +
			      (CString)"Geben Sie einen anderen Pfad an!");
				}
				return -1;
			}
			else
			{
				return -1;
			}
		} 
	} else {
  		AfxMessageBox((CString)"Fehler beim Überprüfen des Projektverzeichnisses!\n");
    	return -1;
    }

	  CStyleTempl::Init(m_VorlagenVerz); //Templates initialisieren
  	  SelectedStyle = CStyleTempl::Find("shop4");

	// Stil ausgewählt Vorlagen kopieren
	if (SelectedStyle) {
	   if  ((selected_layout == 0) || (selected_layout == 3)) { //ACHTUNG LO_BOTH
			SelectedStyle->CartTempl   = SelectedStyle->Cart2Templ;
	   }
	   CString templ = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\..\\template";
	   SelectedStyle->CopyFiles(templ,m_VorlagenVerz, 1); 
	}
	return CPropertyPage::OnWizardNext();
}

void CNewShopP1::OnCheck1() 
{
	UpdateData();
	//m_stilliste.EnableWindow(m_kopieren); 
}

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CNewShopP2
CNewShopP2::CNewShopP2(ShopWizzard* sw,int IDCaption) : CPropertyPage(CNewShopP2::IDD, IDCaption)
{
	//{{AFX_DATA_INIT(CNewShopP2)
	m_server_cgibin_alias = _T("");
	m_serverkatalogverz_asym = _T("");
	//}}AFX_DATA_INIT
	shopwizzard = sw;
}

CNewShopP2::~CNewShopP2()
{
}

void CNewShopP2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewShopP2)
	DDX_SERVER_CGIBIN(pDX, IDC_SERVER_CGIBIN, m_server_cgibin);
	DDX_SERVER_KATALOGVERZ(pDX, IDC_SERVER_KATALOGVERZ, m_server_katalogverz);
	DDX_Text(pDX, IDC_STARTSEITE, m_startseite);
	DDX_Text(pDX, IDC_WEBSERVER, m_webserver);
	DDX_Text(pDX, IDC_SERVER_CGIBIN_ALIAS, m_server_cgibin_alias);
	//}}AFX_DATA_MAP
/*	DDX_Control(pDX, IDC_MFCFONTCOMBO1, m_fontcombobox);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON1, m_color_button);*/
}


BEGIN_MESSAGE_MAP(CNewShopP2, CPropertyPage)
	//{{AFX_MSG_MAP(CNewShopP2)
	ON_BN_CLICKED(IDC_ERWEITERT, OnErweitert)
	ON_WM_CANCELMODE()
	ON_BN_CLICKED(IDC_ERWEITERT2, OnErweitert2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CNewShopP2::OnSetActive() 
{

	if(shopwizzard)
		shopwizzard->ps->SetWizardButtons(PSWIZB_NEXT|PSWIZB_BACK);
	return CPropertyPage::OnSetActive();
}


BOOL CNewShopP2::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();


	if(shopwizzard)
		GetDlgItem(IDC_ERWEITERT)->ShowWindow(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}



void CNewShopP2::OnErweitert() {
	CWebIndexDlg dlg;
	dlg.m_index	 = (BOOL) my_auto;
	dlg.m_index2 = (BOOL) my_auto2;

	if (dlg.DoModal()==IDOK) {
		my_auto  = (int) dlg.m_index;
		my_auto2 = (int) dlg.m_index2;
	}
}

void CNewShopP2::OnErweitert2() 
{
	CNewShop_Erw2  dlg;
	dlg.m_server_katalogverzasym = m_serverkatalogverz_asym;
	if (dlg.DoModal()==IDOK) {
		m_serverkatalogverz_asym = dlg.m_server_katalogverzasym;
	}
}

void AFXAPI DDX_SERVER_KATALOGVERZ(CDataExchange* pDX, int nIDC, CString &str)
{
	TCHAR szWindowText[128];
	HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);


    if (pDX->m_bSaveAndValidate)
	{
		::GetWindowText(hWndCtrl, szWindowText, 127);

        if (strlen(szWindowText) < 2)
		{
			AfxMessageBox("Das Katalogverzeichnis darf nicht leer sein.\n Es muss ein Ordnername  (z.B. meinkatalog) angegeben werden.",MB_ICONSTOP);

			pDX->Fail();
		} else 
			str = szWindowText;
	}
	else
	{
		::SetWindowText(hWndCtrl, str.GetBufferSetLength(128));
	}
}

void AFXAPI DDX_SERVER_CGIBIN(CDataExchange* pDX, int nIDC, CString &str)
{
	TCHAR szWindowText[128];
	HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);


    if (pDX->m_bSaveAndValidate)
	{
		::GetWindowText(hWndCtrl, szWindowText, 127);

        if (strlen(szWindowText) == 0)
		{
			AfxMessageBox("Das CGI-BIN Verzeichnis darf nicht leer sein.",MB_ICONSTOP);

			pDX->Fail();
		} else 
			str = szWindowText;
	}
	else
	{
		::SetWindowText(hWndCtrl, str.GetBufferSetLength(128));
	}
}

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CNewShopP3
CNewShopP3::CNewShopP3(ShopWizzard* sw,int IDCaption) : CPropertyPage(CNewShopP3::IDD, IDCaption)
{
	//{{AFX_DATA_INIT(CNewShopP3)
	m_server_cgibin = _T("");
	m_server_cgibin_alias = _T("");
	m_webserver = _T("");
	//}}AFX_DATA_INIT
	shopwizzard = sw;
}

CNewShopP3::~CNewShopP3()
{
}

void CNewShopP3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewShopP3)
	DDX_Text(pDX, IDC_SERVER_CGIBIN, m_server_cgibin);
	DDX_Text(pDX, IDC_SERVER_CGIBIN_ALIAS, m_server_cgibin_alias);
	DDX_Text(pDX, IDC_WEBSERVER, m_webserver);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNewShopP3, CPropertyPage)
	//{{AFX_MSG_MAP(CNewShopP3)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CNewShopP3::OnSetActive() 
{
	if(shopwizzard)
		shopwizzard->ps->SetWizardButtons(PSWIZB_NEXT|PSWIZB_BACK);
	return CPropertyPage::OnSetActive();
}


/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CNewShopP3
CNewShopP3b::CNewShopP3b(ShopWizzard* sw,int IDCaption) : CPropertyPage(CNewShopP3b::IDD, IDCaption)
{
	//{{AFX_DATA_INIT(CNewShopP3b)
	//}}AFX_DATA_INIT
	shopwizzard = sw;
}

CNewShopP3b::~CNewShopP3b()
{
}

void CNewShopP3b::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewShopP3b)
	DDX_Text(pDX, IDC_SWEBSERVER, m_secure_webserver);
	DDX_Check(pDX, IDC_CRYPT_ON, m_crypt_on);
	DDX_Check(pDX, IDC_PW_VERSCHLUESSELN,m_bMD5PWDOnline);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNewShopP3b, CPropertyPage)
	//{{AFX_MSG_MAP(CNewShopP3b)
	ON_BN_CLICKED(IDC_PW_VERSCHLUESSELN, OnChange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CNewShopP3b::OnSetActive() 
{
	if(shopwizzard)
		shopwizzard->ps->SetWizardButtons(PSWIZB_NEXT|PSWIZB_BACK);
	return CPropertyPage::OnSetActive();
}


void CNewShopP3b::OnChange() {
	pISTOOLDOC->m_shop.setDatenbankschema_veraendert(DB_PASSWORD_ENCYPTION_CHANGED,DBX_REMOTE);
}




BOOL CNewShopP3::OnInitDialog() 
{

	CPropertyPage::OnInitDialog();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

BOOL CNewShopP3b::OnInitDialog() 
{

	CPropertyPage::OnInitDialog();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}






void CNewShopP2::OnChangeServerKatSonder() 
{
	// TODO: Wenn dies ein RICHEDIT-Steuerelement ist, sendet das Steuerelement diese

	// Benachrichtigung nicht, bevor Sie nicht die Funktion CPropertyPage::OnInitDialog()

	// überschreiben und CRichEditCrtl().SetEventMask() aufrufen, wobei

	// eine ODER-Operation mit dem Attribut ENM_CHANGE und der Maske erfolgt.

	

	// TODO: Fügen Sie hier Ihren Code für die Benachrichtigungsbehandlungsroutine des Steuerelements hinzu

	
}


void CNewShopP1::OnBnClickedRadio1(){
	CStatic* ps = (CStatic*)this->GetDlgItem(IDC_BM1);
	ps->SetBitmap((HBITMAP)bitBOTH);
	selected_layout = CShop::Layouts::LO_BOTH;
}

void CNewShopP1::OnBnClickedRadio2()
{
	CStatic* ps = (CStatic*)this->GetDlgItem(IDC_BM1);
	ps->SetBitmap((HBITMAP)bitLEFT);
	selected_layout = CShop::Layouts::LO_LEFT;
}

void CNewShopP1::OnBnClickedRadio3()
{
	CStatic* ps = (CStatic*)this->GetDlgItem(IDC_BM1);
	ps->SetBitmap((HBITMAP)bitRIGHT);
	selected_layout = CShop::Layouts::LO_RIGHT;
}

void CNewShopP1::OnBnClickedRadio4()
{
	CStatic* ps = (CStatic*)this->GetDlgItem(IDC_BM1);
	ps->SetBitmap((HBITMAP)bitNONE);
	selected_layout = CShop::Layouts::LO_NONE;
}

void CNewShopP1::OnBnClickedBtnHinweise()
{
	AfxMessageBox("Tip: Verwenden Sie einen der Demoshops als \
Grundlage für Ihren Shop.\r\nMöchten Sie dennoch einen Shop von Grund auf neu \
erstellen,\r\nso verzichten Sie auf Frames. Alle in den Framelayouts verwendeten\r\n\
Features (Navigation, sichtbarer Warenkorb) können auch leicht im\r\n\
framelosen Layout realisiert werden.");
}

void CNewShopP1::OnBnClickedButton1()
{
	
	// TODO: Fügen Sie hier Ihren Kontrollbehandlungscode für die Benachrichtigung ein.

}


// CNewShopP5-Dialogfeld


CNewShopP5::CNewShopP5(ShopWizzard* sw,int IDCaption) : CPropertyPage(CNewShopP5::IDD, IDCaption)	
, m_haendler_name(_T("My Company"))
, m_haendl_email(_T("office@company.com"))
, m_haendl_hp(_T("http://www.company.com"))
, m_haendl_betreff_bestell(_T("Neue Bestellung"))
, m_haendl_betreff_best(_T("Ihre Bestellung bei My Company"))
, m_haendler_adresse(_T("My Company<br>Weg 7<br>12345 Musterstadt<br>"))
, m_haendler_logo(_T("images/other/company-logo.jpg"))
{
	shopwizzard = sw;
}

CNewShopP5::~CNewShopP5()
{
}

void CNewShopP5::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewShopP3)
	DDX_Text(pDX, IDC_EDIT3, m_haendler_name);
	DDX_Text(pDX, IDC_HAENDL_EMAIL, m_haendl_email);
	DDX_Text(pDX, IDC_HAENDL_HP, m_haendl_hp);
	DDX_Text(pDX, IDC_HAENDL_BETR_BESTELL, m_haendl_betreff_bestell);
	DDX_Text(pDX, IDC_HAENDL_BETR_BEST, m_haendl_betreff_best);
	DDX_Text(pDX, IDC_RICHEDIT21, m_haendler_adresse);
	DDX_Text(pDX, IDC_EDIT1, m_haendler_logo);
	//}}AFX_DATA_MAP


	
}


BOOL CNewShopP5::OnSetActive()
{
	shopwizzard->ps->SetWizardButtons(PSWIZB_NEXT|PSWIZB_BACK);
	return CPropertyPage::OnSetActive();
}

LRESULT CNewShopP5::OnWizardNext()
{
	CString a, b, c, e, f = "";
	GetDlgItemText(IDC_EDIT3, a);
	GetDlgItemText(IDC_HAENDL_EMAIL, b);
	GetDlgItemText(IDC_HAENDL_BETR_BESTELL, e);
	GetDlgItemText(IDC_HAENDL_BETR_BEST, f);
	
	if (a== "" ||b== "" ||e== "" || f== "" ){
		AfxMessageBox("Bitte füllen Sie alle Felder aus");
		return -1;
	}
	return CPropertyPage::OnWizardNext();
}


BEGIN_MESSAGE_MAP(CNewShopP5, CPropertyPage)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
END_MESSAGE_MAP()




CNewShopP6::CNewShopP6(ShopWizzard* sw,int IDCaption) : CPropertyPage(CNewShopP6::IDD, IDCaption)
, m_sum_hname(_T(""))
, m_sum_path(_T(""))
, m_sum_hHP(_T(""))
, m_sum_hEmail(_T(""))
, m_sum_hBetr_Bestell(_T(""))
, m_sum_hBetr_Bestaet(_T(""))
, m_sum_srv_online(_T(""))
, m_sum_srv_offline(_T(""))
, m_sum_online_kat(_T(""))
, m_sum_online_cgi(_T(""))
, m_sum_online_secure(_T(""))
, m_sum_offline_cgi(_T(""))
, m_sum_online_katAsym(_T(""))
, m_sum_firstpage_templ(_T(""))
, m_sum_firstpage_descr(_T(""))
, m_sum_online_httpAlias(_T(""))
, m_sum_online_indexpage(_T(""))
, m_sum_offline_httpAlias(_T(""))
, m_sum_haendler_adresse(_T(""))
, m_sum_haendler_logo(_T(""))
{
	shopwizzard = sw;
}

CNewShopP6::~CNewShopP6()
{
}

void CNewShopP6::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_HNAME, m_sum_hname);
	DDX_Text(pDX, IDC_SH_COP_TO, m_sum_path);
	DDX_Text(pDX, IDC_HHP, m_sum_hHP);
	DDX_Text(pDX, IDC_HEMAIL, m_sum_hEmail);
	DDX_Text(pDX, IDC_HBETR_BESTELL, m_sum_hBetr_Bestell);
	DDX_Text(pDX, IDC_H_BETR_BESTAET, m_sum_hBetr_Bestaet);
	DDX_Text(pDX, IDC_SUM_SRV_ONL, m_sum_srv_online);
	DDX_Text(pDX, IDC_SUM_SRV_OFFL, m_sum_srv_offline);
	DDX_Text(pDX, IDC_SUM_ONL_KAT, m_sum_online_kat);
	DDX_Text(pDX, IDC_SUM_ONL_CGI, m_sum_online_cgi);
	DDX_Text(pDX, IDC_SUM_ONL_SEC, m_sum_online_secure);
	DDX_Text(pDX, IDC_SUM_OFFL_CGI, m_sum_offline_cgi);
	DDX_Text(pDX, IDC_SUM_ONL_KAT_ASYM, m_sum_online_katAsym);
	//DDX_Text(pDX, IDC_SUM_FP_VORL, m_sum_firstpage_templ);
	//DDX_Text(pDX, IDC_SUM_FP_DESCR, m_sum_firstpage_descr);
	DDX_Text(pDX, IDC_SUM_ONL_HTTPALIAS, m_sum_online_httpAlias);
	DDX_Text(pDX, IDC_SUM_ONL_INDEXP, m_sum_online_indexpage);
	DDX_Text(pDX, IDC_SUM_OFFL_HTTPAL, m_sum_offline_httpAlias);
	DDX_Text(pDX, IDC_HADRESSE, m_sum_haendler_adresse);
	DDX_Text(pDX, IDC_HLOGO, m_sum_haendler_logo);
}


BEGIN_MESSAGE_MAP(CNewShopP6, CPropertyPage)
END_MESSAGE_MAP()


// CNewShopP6-Meldungshandler

BOOL CNewShopP6::OnSetActive()
{
	//Eintragen der getroffenen Einstellungen in die Zusammenfassungsseite
	shopwizzard->ps->SetWizardButtons(PSWIZB_FINISH|PSWIZB_BACK);

	CPropertyPage::OnInitDialog();
	m_sum_hname = shopwizzard->ps->m_pPage5->m_haendler_name;
	m_sum_hHP = shopwizzard->ps->m_pPage5->m_haendl_hp;
	m_sum_hEmail = shopwizzard->ps->m_pPage5->m_haendl_email;
	m_sum_hBetr_Bestell = shopwizzard->ps->m_pPage5->m_haendl_betreff_bestell;
	m_sum_hBetr_Bestaet = shopwizzard->ps->m_pPage5->m_haendl_betreff_best;
	m_sum_path = shopwizzard->ps->m_pPage1->m_VorlagenVerz;
	m_sum_srv_online = shopwizzard->ps->m_pPage2->m_webserver;
	m_sum_srv_offline = shopwizzard->ps->m_pPage3->m_webserver;
	m_sum_offline_httpAlias = shopwizzard->ps->m_pPage3->m_server_cgibin_alias;
	m_sum_online_indexpage = shopwizzard->ps->m_pPage2->m_startseite;
	m_sum_online_kat = shopwizzard->ps->m_pPage2->m_server_katalogverz;
	m_sum_online_cgi = shopwizzard->ps->m_pPage2->m_server_cgibin;
	m_sum_online_httpAlias = shopwizzard->ps->m_pPage2->m_server_cgibin_alias;
	m_sum_online_secure = shopwizzard->ps->m_pPage3b->m_secure_webserver;
	m_sum_offline_cgi = shopwizzard->ps->m_pPage3->m_server_cgibin;
	m_sum_online_katAsym = shopwizzard->ps->m_pPage2->m_serverkatalogverz_asym;
	m_sum_haendler_adresse = shopwizzard->ps->m_pPage5->m_haendler_adresse;
	m_sum_haendler_logo = shopwizzard->ps->m_pPage5->m_haendler_logo;

	UpdateData(FALSE);
	return CPropertyPage::OnSetActive();
}



//BOOL CNewShopP6::OnInitDialog()
//{
//	
//
//	// TODO:  hier zusätzliche Initialisierung hinzufügen.
//
//	return TRUE;  // return TRUE unless you set the focus to a control
//	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
//}

void CNewShopP5::OnBnClickedButton1()
{
	//HändlerLogo hinzufügen (Button durchsuchen)
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(this->shopwizzard->ps->m_pPage1->m_VorlagenVerz,&m_haendler_logo);
	UpdateData(FALSE);
	// TODO: Fügen Sie hier Ihren Kontrollbehandlungscode für die Benachrichtigung ein.
}
