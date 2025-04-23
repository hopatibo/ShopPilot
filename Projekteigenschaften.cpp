// Projekteigenschaften.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "CatObj.h"
#include "Projekteigenschaften.h"
#include "util.h"
#include ".\projekteigenschaften.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CProjekteigenschaften 


CProjekteigenschaften::CProjekteigenschaften(CIstoolDoc *doc, CWnd* pParent /*=NULL*/)
	: CDialog(CProjekteigenschaften::IDD, pParent)
	, m_kundenanz(0)
	, m_auftraganz(0)
	, m_impdatenbank(_T(""))
{
	//{{AFX_DATA_INIT(CProjekteigenschaften)
	m_artikel = 0;
	m_dateien = 0;
	m_listen = 0;
	m_pdatei = _T("");
	m_seiten = 0;
	m_dateienext = 0;
	m_schema = 0;
	m_lizenztyp = _T("");
	m_varianten = 0;
	m_datenbank = _T("");
	m_datenbank_lokal = _T("");
	//}}AFX_DATA_INIT
	mydoc = doc;
}


void CProjekteigenschaften::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CProjekteigenschaften)
	DDX_Text(pDX, IDC_ARTIKEL, m_artikel);
	DDX_Text(pDX, IDC_DATEIEN, m_dateien);
	DDX_Text(pDX, IDC_LISTEN, m_listen);
	DDX_Text(pDX, IDC_PDATEI, m_pdatei);
	DDX_Text(pDX, IDC_SEITEN, m_seiten);
	DDX_Text(pDX, IDC_DATEIENEXT, m_dateienext);
	DDX_Text(pDX, IDC_OBJSCHEMA, m_schema);
	DDX_Text(pDX, IDC_LIZENZTYP, m_lizenztyp);
	DDX_Text(pDX, IDC_VARIANTEN, m_varianten);
	DDX_Text(pDX, IDC_DATENBANK, m_datenbank);
	DDX_Text(pDX, IDC_DATENBANK_LOKAL, m_datenbank_lokal);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_KUNDEN, m_kundenanz);
	DDX_Text(pDX, IDC_AUFTRAEGE, m_auftraganz);
	DDX_Text(pDX, IDC_IMPDATENBANK, m_impdatenbank);
	DDX_Text(pDX, IDC_ADRESSEN, m_adressen);
	DDX_Text(pDX, IDC_SUBCAT_ITEMS, m_subcat_items);
	DDX_Text(pDX, IDC_HAENDLER, m_haendler);
}


BEGIN_MESSAGE_MAP(CProjekteigenschaften, CDialog)
	//{{AFX_MSG_MAP(CProjekteigenschaften)
	ON_BN_CLICKED(IDC_DSN_LOESCHEN, OnDsnLoeschen)
	//}}AFX_MSG_MAP
	ON_EN_CHANGE(IDC_SEITEN, OnEnChangeSeiten)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CProjekteigenschaften 

BOOL CProjekteigenschaften::OnInitDialog() 
{
	m_lizenztyp = CUtil::LicenseTyp(mydoc->m_shop.WebServer,mydoc->m_shop.LicenseKey);
	m_artikel = mydoc->myitems.GetCount();
	m_seiten  = mydoc->mypages.GetCount();
	m_listen  = mydoc->myalists.GetCount();
	m_varianten=mydoc->mysubitems.GetCount();
	m_dateien = CFileObj::GetCount(); 
	m_dateienext = mydoc->myextfiles.GetCount();
	m_pdatei = mydoc->m_shop.m_Catalog;
	m_schema = SCHEMA;
	m_datenbank = CUtil::ReplaceDBPWD(mydoc->m_shop.m_db_name);
	m_datenbank_lokal = CUtil::ReplaceDBPWD(mydoc->m_shop.m_loc_db_name);
	m_kundenanz = mydoc->myuserlist.GetCount();
	m_adressen = mydoc->myaddresslist.GetCount();
	m_subcat_items = mydoc->mysubcatalogs.GetCount();
	m_haendler = mydoc->myhaendlerlist.GetCount();

	m_impdatenbank =  mydoc->m_shop.od_database;

	CStatObjList &sl = mydoc->mystats;
	if (!sl.IsEmpty())
		m_auftraganz = sl.GetHead()->myorders.GetCount();
	else
		m_auftraganz = 0;

	CDialog::OnInitDialog();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CProjekteigenschaften::OnDsnLoeschen() 
{
	if (AfxMessageBox("Sind Sie sicher, dass Sie die ODBC-DSN Angaben löschen wollen",
					   MB_YESNO | MB_ICONQUESTION) != IDYES) return;
	m_datenbank=mydoc->m_shop.m_db_name = "";
	m_datenbank_lokal = mydoc->m_shop.m_loc_db_name = "";
	UpdateData(FALSE);
}

void CProjekteigenschaften::OnEnChangeSeiten()
{
	// TODO:  Falls dies ein RICHEDIT-Steuerelement ist, wird das Kontrollelement
	// diese Benachrichtigung nicht senden, es sei denn, Sie setzen den CDialog::OnInitDialog() außer Kraft.
	// Funktion und Aufruf CRichEditCtrl().SetEventMask()
	// mit dem ENM_CHANGE-Flag ORed in der Eingabe.

	// TODO:  Fügen Sie hier Ihren Code für die Kontrollbenachrichtigungsbehandlung ein.
}
