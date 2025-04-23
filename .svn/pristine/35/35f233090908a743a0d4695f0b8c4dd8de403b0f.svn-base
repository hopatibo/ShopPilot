// SuchenDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "SuchenDlg.h"
#include "catobj.h"
#include "catattrib.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSuchenDlg 


CSuchenDlg::CSuchenDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSuchenDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSuchenDlg)
	m_bis = 0.0;
	m_detail = FALSE;
	m_descr = TRUE;
	m_ergaenz1 = FALSE;
	m_ergaenz2 = FALSE;
	m_itemid = TRUE;
	m_preisbis = FALSE;
	m_preisvon = FALSE;
	m_suchbegriff = _T("");
	m_von = 0.0;
	m_zusatz = FALSE;
	m_dateien = FALSE;
	m_ergaenz4 = FALSE;
	m_ergaenz3 = FALSE;
	m_grossklein = FALSE;
	m_varianten = TRUE;
	m_lists = FALSE;
	//}}AFX_DATA_INIT
	m_arttyp=ARTTYP_ALL;
	m_kattyp = KATTYP_HAUPT;
	m_strBenutzerdef = "";
	m_suche_typ = SUCHE_TEILWORT;

	// Verknüpfungen per Default anzeigen
	m_bHideLinkItems = FALSE;
}


void CSuchenDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSuchenDlg)
	DDX_Control(pDX, IDC_ARTIKLEEIGENSCHAFT, m_artikeleigenschaft);
	DDX_Control(pDX, IDC_KATALOG, m_katalog);
	DDX_Text(pDX, IDC_BIS, m_bis);
	DDV_MinMaxDouble(pDX, m_bis, 0., 99999999.);
	DDX_Check(pDX, IDC_DEATIL, m_detail);
	DDX_Check(pDX, IDC_DESCR, m_descr);
	DDX_Check(pDX, IDC_ERGAENZ1, m_ergaenz1);
	DDX_Check(pDX, IDC_ERGAENZ2, m_ergaenz2);
	DDX_Check(pDX, IDC_ITEMID, m_itemid);
	DDX_Check(pDX, IDC_PREISBIS_CHECK, m_preisbis);
	DDX_Check(pDX, IDC_PREISVON_CHECK, m_preisvon);
	DDX_Text(pDX, IDC_SUCHBEGRIFF, m_suchbegriff);
	DDX_Text(pDX, IDC_VON, m_von);
	DDX_Check(pDX, IDC_ZUSATZ, m_zusatz);
	DDX_Check(pDX, IDC_DATEIEN, m_dateien);
	DDX_Check(pDX, IDC_ERGAENZ6, m_ergaenz4);
	DDX_Check(pDX, IDC_ERGAENZ5, m_ergaenz3);
	DDX_Check(pDX, IDC_GROSSKLEIN, m_grossklein);
	DDX_Check(pDX, IDC_VARIANTS, m_varianten);
	DDX_Check(pDX, IDC_CHKLISTS, m_lists);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_USERDEFFIELD, m_ctrlBenutzerdef);
	DDX_Control(pDX, IDC_TYPSUCHE, m_typsuche);
}


BEGIN_MESSAGE_MAP(CSuchenDlg, CDialog)
	//{{AFX_MSG_MAP(CSuchenDlg)
	ON_BN_CLICKED(IDC_PREISBIS_CHECK, OnSuchbegriffSelect)
	ON_CBN_SELCHANGE(IDC_KATALOG, OnSelchangeKatalog)
	ON_CBN_SELCHANGE(IDC_USERDEFFIELD, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_PREISVON_CHECK, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_ITEMID, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_ERGAENZ2, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_ERGAENZ1, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_DESCR, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_DEATIL, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_ZUSATZ, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_DATEIEN, OnSuchbegriffSelect)
	ON_BN_CLICKED(IDC_CHKLISTS, OnSuchbegriffSelect)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSuchenDlg 

void CSuchenDlg::OnSuchbegriffSelect() 
{
	UpdateData();
	m_ctrlBenutzerdef.GetLBText(m_ctrlBenutzerdef.GetCurSel(), m_strBenutzerdef);
	GetDlgItem(IDC_VON)->EnableWindow(m_preisvon); 		
	GetDlgItem(IDC_BIS)->EnableWindow(m_preisbis); 	
	GetDlgItem(IDC_SUCHBEGRIFF)->EnableWindow(m_descr || m_detail || m_ergaenz1 || m_ergaenz2
	|| m_ergaenz3 || m_ergaenz4 || m_itemid || m_zusatz || m_dateien || m_lists || (m_strBenutzerdef != "")); 	
}

BOOL CSuchenDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	GetDlgItem(IDC_VON)->EnableWindow(m_preisvon); 		
	GetDlgItem(IDC_BIS)->EnableWindow(m_preisbis); 	
	GetDlgItem(IDC_SUCHBEGRIFF)->EnableWindow(m_descr || m_detail || m_ergaenz1 ||
		m_ergaenz2 || m_ergaenz3 || m_ergaenz4 || m_itemid || m_zusatz || m_dateien || m_lists || (m_strBenutzerdef != "")); 	

	m_artikeleigenschaft.SetCurSel(m_arttyp);
	m_artikeleigenschaft.EnableWindow(FALSE);	

	m_katalog.SetCurSel(m_kattyp);

	// Benutzerdefinierte Felder Item
	m_ctrlBenutzerdef.InsertString(-1, "");
	int iSelect = 0;
	int iCur = 0;
    POSITION pos = CItem::extra_attrib_name.GetHeadPosition();
	while (pos) {  // erstes CItem holen
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(pos);
		if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
			iCur++;
			m_ctrlBenutzerdef.InsertString(-1, an->name);
			if (an->name == m_strBenutzerdef) { iSelect = iCur; }
		}
		CItem::extra_attrib_name.GetNext(pos);
	}
	m_ctrlBenutzerdef.SetCurSel(iSelect);

	m_typsuche.InsertString(-1, "Teilwort Suche");
	m_typsuche.InsertString(-1, "Exakte Suche");

	if (m_suche_typ) //SUCHE_EXACT
		m_typsuche.SetCurSel(1);
	else 
		m_typsuche.SetCurSel(0);

	OnSelchangeKatalog();
	return TRUE;  // return TRUE unless you set the focus to a control
              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CSuchenDlg::OnSelchangeKatalog() 
{
	if ((m_kattyp = m_katalog.GetCurSel()) != KATTYP_HAUPT) m_artikeleigenschaft.EnableWindow(TRUE);
	else { m_artikeleigenschaft.EnableWindow(FALSE); m_artikeleigenschaft.SetCurSel(ARTTYP_ALL); }
}



void CSuchenDlg::OnOK() 
{
	// TODO: Zusätzliche Prüfung hier einfügen
	m_kattyp = m_katalog.GetCurSel();
	m_arttyp = m_artikeleigenschaft.GetCurSel();
	if (m_ctrlBenutzerdef.GetCurSel() > -1) 
		m_ctrlBenutzerdef.GetLBText(m_ctrlBenutzerdef.GetCurSel(), m_strBenutzerdef);
	else
		m_strBenutzerdef = "";

	m_suche_typ = m_typsuche.GetCurSel();

	CDialog::OnOK();
}

void CSuchenDlg::OnCancel() 
{
	m_kattyp = m_katalog.GetCurSel();
	m_arttyp = m_artikeleigenschaft.GetCurSel();
	if (m_ctrlBenutzerdef.GetCurSel() > -1) 
		m_ctrlBenutzerdef.GetLBText(m_ctrlBenutzerdef.GetCurSel(), m_strBenutzerdef);
	else
		m_strBenutzerdef = "";

	CDialog::OnCancel();
}
