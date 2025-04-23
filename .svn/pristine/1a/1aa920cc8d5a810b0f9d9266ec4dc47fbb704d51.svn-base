// CartLayoutPg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "CartLayoutPg.h"
#include "Util.h"
#include "CatObj.h"
#include "FileDialogs.h"
#include "pilotini.h"

#include <stdio.h>
#include <process.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CCartLayoutPg 

IMPLEMENT_DYNCREATE(CCartLayoutPg, CPropertyPage)

CCartLayoutPg::CCartLayoutPg(CFrame* myf) : CPropertyPage(CCartLayoutPg::IDD)
{
	frame = myf;
}

CCartLayoutPg::~CCartLayoutPg()
{
}

void CCartLayoutPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCartLayoutPg)
	DDX_Text(pDX, IDC_B_BREITE, m_b_breite);
	DDV_MinMaxInt(pDX, m_b_breite, 0,100);
	DDX_Text(pDX, IDC_B_HOEHE, m_b_hoehe);
	DDV_MinMaxInt(pDX, m_b_hoehe, 0, 100);
	DDX_Text(pDX, IDC_F_HOEHE, m_f_hoehe);
	DDV_MinMaxInt(pDX, m_f_hoehe, 0, 1000);
	DDX_Check(pDX, IDC_SCROLL, m_scroll);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Check(pDX, IDC_BORDER, m_border);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCartLayoutPg, CPropertyPage)
	//{{AFX_MSG_MAP(CCartLayoutPg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CCartLayoutPg 
void CCartLayoutPg::OnVorlAusw() 
{   
	UpdateData();

	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);

	UpdateData(FALSE);
}

BOOL CCartLayoutPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CSpinButtonCtrl* sp;
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SF_HOEHE);
	sp->SetRange(0,1000);
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SB_BREITE);
	sp->SetRange(0,100);
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SB_HOEHE);
	sp->SetRange(0,100);

	m_b_breite = frame->Get_b_breite();
	m_b_hoehe = frame->Get_b_hoehe();
	m_f_hoehe = frame->Get_f_hoehe();
	m_scroll = frame->Get_scroll();
	m_template = frame->GetTemplate();
	m_border = frame->Get_border();
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CCartLayoutPg::OnOK() 
{
	UpdateData();

	frame->Set_b_breite(m_b_breite);
	frame->Set_b_hoehe(m_b_hoehe); 
	frame->Set_f_hoehe(m_f_hoehe); 
	frame->Set_scroll(m_scroll); 
	frame->SetTemplate(m_template);
	frame->Set_border(m_border);  
	
	CPropertyPage::OnOK();
}













/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CNaviLayoutPg 

IMPLEMENT_DYNCREATE(CNaviLayoutPg, CPropertyPage)

CNaviLayoutPg::CNaviLayoutPg(CFrame* myf) : CPropertyPage(CNaviLayoutPg::IDD)
{
	frame = myf;
}

CNaviLayoutPg::~CNaviLayoutPg()
{
}

void CNaviLayoutPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNaviLayoutPg)
	DDX_Text(pDX, IDC_B_BREITE, m_b_breite);
	DDV_MinMaxInt(pDX, m_b_breite, 0,100);
	DDX_Text(pDX, IDC_B_HOEHE, m_b_hoehe);
	DDV_MinMaxInt(pDX, m_b_hoehe, 0, 100);
	DDX_Text(pDX, IDC_F_HOEHE, m_f_hoehe);
	DDV_MinMaxInt(pDX, m_f_hoehe, 0, 1000);
	DDX_Check(pDX, IDC_SCROLL, m_scroll);
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Check(pDX, IDC_BORDER, m_border);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNaviLayoutPg, CPropertyPage)
	//{{AFX_MSG_MAP(CNaviLayoutPg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CNaviLayoutPg 
void CNaviLayoutPg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

BOOL CNaviLayoutPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	CSpinButtonCtrl* sp;
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SF_HOEHE);
	sp->SetRange(0,1000);
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SB_BREITE);
	sp->SetRange(0,100);
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SB_HOEHE);
	sp->SetRange(0,100);

	m_b_breite = frame->Get_b_breite();
	m_b_hoehe = frame->Get_b_hoehe();
	m_f_hoehe = frame->Get_f_hoehe();
	m_scroll = frame->Get_scroll();
	m_template = frame->GetTemplate();
	m_border = frame->Get_border();
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CNaviLayoutPg::OnOK() 
{
	UpdateData();

	frame->Set_b_breite(m_b_breite);
	frame->Set_b_hoehe(m_b_hoehe); 
	frame->Set_f_hoehe(m_f_hoehe); 
	frame->Set_scroll(m_scroll); 
	frame->SetTemplate(m_template);
	frame->Set_border(m_border);  
	
	CPropertyPage::OnOK();
}


void CNaviLayoutPg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);	
}












/////////////////////////////////////////////////////////////////////////////
// Eigenschaftenseite CCartShowWkPg 

IMPLEMENT_DYNCREATE(CCartShowWkPg, CPropertyPage)

CCartShowWkPg::CCartShowWkPg(CFrame* myf) : CPropertyPage(CCartShowWkPg::IDD)
, m_radio(0)
, m_reloadsperre_deaktiv(FALSE)
{
	frame = myf;
}

CCartShowWkPg::~CCartShowWkPg()
{
}

void CCartShowWkPg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCartShowWkPg)
	DDX_Text(pDX, IDC_TEMPLATE, m_template);
	DDX_Check(pDX, IDC_KEINWARENKORB, m_keinwarenkorb);
	DDX_Check(pDX, IDC_POSITIONENZAEHLEN, m_positionenzaehlen);
	//}}AFX_DATA_MAP
	DDX_Radio(pDX, IDC_RADIO, m_radio);
	DDX_Check(pDX, IDC_RELOADSPERRE, m_reloadsperre_deaktiv);
}


BEGIN_MESSAGE_MAP(CCartShowWkPg, CPropertyPage)
	//{{AFX_MSG_MAP(CCartShowWkPg)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CCartShowWkPg 
void CCartShowWkPg::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgHTML(m_VorlagenVerz,&m_template);
	UpdateData(FALSE);
}

BOOL CCartShowWkPg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_template = frame->GetAltCartTempl();
	m_keinwarenkorb = frame->GetKeinWarenkorb();
	m_positionenzaehlen = frame->GetPositionenZaehlen();
	m_reloadsperre_deaktiv =frame->GetReloadsperreDeaktiv();
	if (frame->GetLetzteSeiteAnzeigen()) {
		m_radio = 1;
	} else { 
		m_radio = 0;
	}
	UpdateData(FALSE);	

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}


void CCartShowWkPg::OnOK() 
{
	UpdateData();

	frame->SetAltCartTempl(m_template);
	frame->SetKeinWarenkorb(m_keinwarenkorb==TRUE);
	frame->SetPositionenZaehlen(m_positionenzaehlen==TRUE);
	frame->SetReloadsperreDeaktiv(m_reloadsperre_deaktiv==TRUE);

	frame->SetLetzteSeiteAnzeigen(m_radio != 0);


	CPropertyPage::OnOK();
}

void CCartLayoutPg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);	
}

void CCartShowWkPg::OnEditvorlage() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_template);
	
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// Propertypage CNaviJSMenu 

IMPLEMENT_DYNCREATE(CNaviJSMenu, CPropertyPage)

CNaviJSMenu::CNaviJSMenu(CFrame *myf /*=NULL*/)
	: CPropertyPage(CNaviJSMenu::IDD)
{
	frame = myf;
}

CNaviJSMenu::~CNaviJSMenu()
{
}


void CNaviJSMenu::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNaviJSMenu)
	DDX_Check(pDX, IDC_ENABLEJSMENU, m_enablejsmenue);
	DDX_Check(pDX, IDC_ENABLEPM, m_enablepm);
	DDX_Check(pDX, IDC_JSMENUOBEN, m_jsmenueoben);
	DDX_Text(pDX, IDC_F_HOEHE, m_f_hoehe);
	DDV_MinMaxInt(pDX, m_f_hoehe, 0, 1000);
	DDX_Text(pDX, IDC_ECKE, m_ecke);
	DDX_Text(pDX, IDC_ECKEPLUS, m_eckeplus);
	DDX_Text(pDX, IDC_ECKEMINUS, m_eckeminus);
	DDX_Text(pDX, IDC_T,m_t);
	DDX_Text(pDX, IDC_TPLUS, m_tplus);
	DDX_Text(pDX, IDC_TMINUS, m_tminus);
	DDX_Text(pDX, IDC_VERTIKAL, m_vertikal);
	DDX_Text(pDX, IDC_PLATZHALTER, m_platzhalter);
	DDX_Check(pDX, IDC_AUTOCLOSE, m_autoclose);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNaviJSMenu, CPropertyPage)
	//{{AFX_MSG_MAP(CNaviJSMenu)
	ON_BN_CLICKED(IDC_EDITICON1, OnEditicon1)
	ON_BN_CLICKED(IDC_EDITICON2, OnEditicon2)
	ON_BN_CLICKED(IDC_EDITICON3, OnEditicon3)
	ON_BN_CLICKED(IDC_EDITICON4, OnEditicon4)
	ON_BN_CLICKED(IDC_EDITICON5, OnEditicon5)
	ON_BN_CLICKED(IDC_EDITICON6, OnEditicon6)
	ON_BN_CLICKED(IDC_EDITICON7, OnEditicon7)
	ON_BN_CLICKED(IDC_EDITICON8, OnEditicon8)
	ON_BN_CLICKED(IDC_ICON_AUSW1, OnIconAusw1)
	ON_BN_CLICKED(IDC_ICON_AUSW2, OnIconAusw2)
	ON_BN_CLICKED(IDC_ICON_AUSW3, OnIconAusw3)
	ON_BN_CLICKED(IDC_ICON_AUSW4, OnIconAusw4)
	ON_BN_CLICKED(IDC_ICON_AUSW5, OnIconAusw5)
	ON_BN_CLICKED(IDC_ICON_AUSW6, OnIconAusw6)
	ON_BN_CLICKED(IDC_ICON_AUSW7, OnIconAusw7)
	ON_BN_CLICKED(IDC_ICON_AUSW8, OnIconAusw8)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CNaviJSMenu 

BOOL CNaviJSMenu::OnInitDialog() 
{
	CDialog::OnInitDialog();

    if (!frame->IsJSMenueInitialized()) {
		if (IDYES == AfxMessageBox("Sie haben das Javascript-Menü bislang noch nicht benutzt\n"
		+ (CString) "Möchten Sie das ShopPilot alle Felder mit sinnvollen Werten vorbelegt\n " 
		+ (CString) "und die notwendigen Dateien zum Shop-Projekt hinzufügt.",MB_YESNO)) {
			
			frame->SetDefaults(m_VorlagenVerz);	
		}
	}

	CSpinButtonCtrl* sp;
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_SF_HOEHE);
	sp->SetRange(0,1000);	

	m_f_hoehe = frame->m_naviframeheight;
	m_enablejsmenue = frame->m_enablejsnavi;
	m_jsmenueoben = frame->m_jsmenueoben;

	m_enablepm = frame->m_enablepm;	

	m_ecke = frame->m_ecke.GetFilename();
	m_eckeplus = frame->m_eckeplus.GetFilename();
	m_eckeminus = frame->m_eckeminus.GetFilename();
	m_t = frame->m_t.GetFilename();
	m_tplus = frame->m_tplus.GetFilename();
	m_tminus = frame->m_tminus.GetFilename();
	m_vertikal = frame->m_vertikal.GetFilename();
	m_platzhalter = frame->m_platzhalter.GetFilename();
    m_autoclose = frame->m_jsmautoclose;

    UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CNaviJSMenu::OnOK() 
{
	UpdateData();

	frame->m_naviframeheight = m_f_hoehe; 
	frame->m_enablejsnavi =	m_enablejsmenue;
	frame->m_enablepm =	m_enablepm;
	frame->m_jsmenueoben =	m_jsmenueoben;

	frame->m_ecke.SetFilename(m_ecke);
	frame->m_eckeplus.SetFilename(m_eckeplus);
	frame->m_eckeminus.SetFilename(m_eckeminus);
	frame->m_t.SetFilename(m_t);
	frame->m_tplus.SetFilename(m_tplus);
	frame->m_tminus.SetFilename(m_tminus);
	frame->m_vertikal.SetFilename(m_vertikal);
	frame->m_platzhalter.SetFilename(m_platzhalter);

	frame->m_ecke.enabled = m_enablejsmenue;
	frame->m_eckeplus.enabled = m_enablejsmenue;
	frame->m_eckeminus.enabled = m_enablejsmenue;
	frame->m_t.enabled = m_enablejsmenue;
	frame->m_tplus.enabled = m_enablejsmenue;
	frame->m_tminus.enabled = m_enablejsmenue;
	frame->m_vertikal.enabled = m_enablejsmenue;
	frame->m_platzhalter.enabled = m_enablejsmenue;
    frame->m_jsmautoclose=        m_autoclose;

    CPropertyPage::OnOK();
}

void CNaviJSMenu::OnEditicon1() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_ecke);
}

void CNaviJSMenu::OnEditicon2() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_eckeplus);
}

void CNaviJSMenu::OnEditicon3() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_eckeminus);
}

void CNaviJSMenu::OnEditicon4() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_t);
}

void CNaviJSMenu::OnEditicon5() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_tplus);
}

void CNaviJSMenu::OnEditicon6() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_tminus);
}

void CNaviJSMenu::OnEditicon7() 
{
	// TODO: Unnötige Vars raus...
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_vertikal);
}

void CNaviJSMenu::OnEditicon8() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_platzhalter);
}

void CNaviJSMenu::OnIconAusw1() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_ecke);
	UpdateData(FALSE);
}

void CNaviJSMenu::OnIconAusw2() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_eckeplus);
	UpdateData(FALSE);
	
}

void CNaviJSMenu::OnIconAusw3() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_eckeminus);
	UpdateData(FALSE);
	
}

void CNaviJSMenu::OnIconAusw4() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_t);
	UpdateData(FALSE);
	
}

void CNaviJSMenu::OnIconAusw5() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_tplus);
	UpdateData(FALSE);
	
}

void CNaviJSMenu::OnIconAusw6() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_tminus);
	UpdateData(FALSE);
	
}

void CNaviJSMenu::OnIconAusw7() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_vertikal);
	UpdateData(FALSE);
	
}

void CNaviJSMenu::OnIconAusw8() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_platzhalter);
	UpdateData(FALSE);
	
}



/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// Propertypage CNavJSMExt

IMPLEMENT_DYNCREATE(CNavJSMExt, CPropertyPage)

CNavJSMExt::CNavJSMExt(CFrame *myf /*=NULL*/)
	: CPropertyPage(CNavJSMExt::IDD)
{
	//{{AFX_DATA_INIT(CNavJSMExt)
	m_bgcol = _T("");
	m_bgimg = _T("");
	m_fgcol = _T("");
	m_selbgcol = _T("");
	m_selfgcol = _T("");
	m_font = _T("");
	m_fontsize = 0;
	m_morestyles = _T("");
	//}}AFX_DATA_INIT
	frame = myf;
}

CNavJSMExt::~CNavJSMExt()
{
}


void CNavJSMExt::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNavJSMExt)
	DDX_Text(pDX, IDC_BGCOL, m_bgcol);
	DDX_Text(pDX, IDC_BGIMG, m_bgimg);
	DDX_Text(pDX, IDC_FGCOL, m_fgcol);
	DDX_Text(pDX, IDC_SELBGCOL, m_selbgcol);
	DDX_Text(pDX, IDC_SELFGCOL, m_selfgcol);
	DDX_CBString(pDX, IDC_FONT, m_font);
	DDX_Text(pDX, IDC_FONTSIZE, m_fontsize);
	DDV_MinMaxInt(pDX, m_fontsize, 0, 10);
	DDX_Text(pDX, IDC_TEMPLATE, m_morestyles);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNavJSMExt, CPropertyPage)
	//{{AFX_MSG_MAP(CNavJSMExt)
	ON_BN_CLICKED(IDC_CBGCOL, OnCbgcol)
	ON_BN_CLICKED(IDC_CFGCOL, OnCfgcol)
	ON_BN_CLICKED(IDC_CSELBGCOL, OnCselbgcol)
	ON_BN_CLICKED(IDC_CSELFGCOL, OnCselfgcol)
	ON_BN_CLICKED(IDC_EDITBGIMG, OnEditbgimg)
	ON_BN_CLICKED(IDC_IMG_AUSW, OnImgAusw)
	ON_BN_CLICKED(IDC_EDITVORLAGE, OnEditvorlage)
	ON_BN_CLICKED(IDC_VOR_AUSW, OnVorlAusw)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CNavJSMExt 

BOOL CNavJSMExt::OnInitDialog() 
{
	CDialog::OnInitDialog();

    if (!frame->IsJSMenueInitialized()) {
		if (IDYES == AfxMessageBox("Sie haben das Javascript-Menü bislang noch nicht benutzt\n"
		+ (CString) "Möchten Sie das ShopPilot alle Felder mit sinnvollen Werten vorbelegt\n " 
		+ (CString) "und die notwendigen Dateien zum Shop-Projekt hinzufügt.",MB_YESNO)) {
			
			frame->SetDefaults(m_VorlagenVerz);	
		}
	}
	CSpinButtonCtrl* sp;
	sp = (CSpinButtonCtrl*) GetDlgItem(IDC_S_FONTSIZE);
	sp->SetRange(0,10);

	m_bgcol		= frame->m_bgcol;
	m_bgimg		= frame->m_bgimg.GetFilename();
	m_fgcol		= frame->m_fgcol;
	m_selbgcol	= frame->m_selbgcol;
	m_selfgcol	= frame->m_selfgcol;
	m_font		= frame->m_font;
	m_fontsize	= frame->m_fontsize;
    m_morestyles= frame->m_morestyles.GetFilename();

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CNavJSMExt::OnOK() 
{
	UpdateData();

	frame->m_bgcol=				m_bgcol;
	frame->m_bgimg.SetFilename(m_bgimg); 
	frame->m_fgcol=				m_fgcol;
	frame->m_selbgcol=			m_selbgcol;
	frame->m_selfgcol=			m_selfgcol; 
	frame->m_font=				m_font; 
	frame->m_fontsize=			m_fontsize; 
    frame->m_morestyles.SetFilename(m_morestyles);

	CPropertyPage::OnOK();
}


void CNavJSMExt::OnCbgcol() 
{
	CFileDialogs fd;
    fd.DoDlgColor(&m_bgcol);
	UpdateData(FALSE);
}

void CNavJSMExt::OnCfgcol() 
{
	CFileDialogs fd;
    fd.DoDlgColor(&m_fgcol);
	UpdateData(FALSE);
}

void CNavJSMExt::OnCselbgcol() 
{
	CFileDialogs fd;
    fd.DoDlgColor(&m_selbgcol);
	UpdateData(FALSE);
}

void CNavJSMExt::OnCselfgcol() 
{
	CFileDialogs fd;
    fd.DoDlgColor(&m_selfgcol);
	UpdateData(FALSE);
}

void CNavJSMExt::OnEditbgimg() 
{
	CString p,a;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_bgimg);
}

void CNavJSMExt::OnImgAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgImg(m_VorlagenVerz,&m_bgimg);
	UpdateData(FALSE);	
}

void CNavJSMExt::OnEditvorlage() 
{
	CString p,a, AStr1;
	UpdateData();
	CUtil::EditFile(m_VorlagenVerz + "\\" + m_morestyles);
}

void CNavJSMExt::OnVorlAusw() 
{
	UpdateData();
	CFileDialogs fd;
	fd.DoDlgCss(m_VorlagenVerz,&m_morestyles);
	UpdateData(FALSE);
}
