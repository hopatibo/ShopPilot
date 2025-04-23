// OptionTree.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "OptionTree.h"
#include "IstoolDoc.h"
#include "CatAttrib.h"
#include "Statobj.h"
#include "pilotini.h"
#include "mainfrm.h"
#include "Util.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COptionTree 

COptionTree::COptionTree(CIstoolDoc *p, CWnd* pParent /*=NULL*/)
	: CDialog(COptionTree::IDD, pParent)
{
	//{{AFX_DATA_INIT(COptionTree)
		// HINWEIS: Der Klassen-Assistent fügt hier Elementinitialisierung ein
	//}}AFX_DATA_INIT
	m_pdoc = p;
	disable_selectchange = FALSE;
}


void COptionTree::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionTree)
	DDX_Control(pDX, IDC_TREE, m_tree);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COptionTree, CDialog)
	//{{AFX_MSG_MAP(COptionTree)
	ON_NOTIFY(TVN_SELCHANGED, IDC_TREE, OnSelchangedTree)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten COptionTree 

BOOL COptionTree::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_sheet.Create(this, WS_CHILD | WS_VISIBLE, 0);
	m_sheet.ModifyStyleEx (0, WS_EX_CONTROLPARENT);
	m_sheet.ModifyStyle( 0, WS_TABSTOP );

	CRect rcSheet;
	GetDlgItem( IDC_PSBOX )->GetWindowRect( &rcSheet );
	ScreenToClient( &rcSheet );
	m_sheet.SetWindowPos( NULL, rcSheet.left-7, rcSheet.top-7, 0, 0, 
			SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE );
	

	treeitem[OP_PROJEKT] = m_tree.InsertItem(TVIF_TEXT | TVIF_PARAM,
		"Projekt",0,0,0,0,(long)OP_PROJEKT,0,TVI_ROOT);
	treeitem[OP_DARSTELLUNG] = m_tree.InsertItem(TVIF_TEXT | TVIF_PARAM,
		"Darstellung",0,0,0,0,(long)OP_DARSTELLUNG,0,TVI_LAST);
	treeitem[OP_DATENBANK] = m_tree.InsertItem(TVIF_TEXT | TVIF_PARAM ,
		"Datenbank",0,0,0,0,(long)OP_DATENBANK,0,TVI_LAST);
	treeitem[OP_ERSTELLEN] = m_tree.InsertItem(TVIF_TEXT | TVIF_PARAM ,
		"Online/Offline",0,0,0,0,(long)OP_ERSTELLEN,0,TVI_LAST);
	treeitem[OP_SONSTIGE] = m_tree.InsertItem(TVIF_TEXT | TVIF_PARAM,
		"Global",0,0,0,0,(long)OP_SONSTIGE,0,TVI_LAST);


	ShowSheet(m_actualsheet);
	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}




void COptionTree::InitPages() {
	if (m_pdoc->m_shop.auto_hide == "1")  {
		m_proj_option2.m_auto_hide_check = true;
	} else {
		m_proj_option2.m_auto_hide_check = false;
	}
	if (m_pdoc->m_shop.auto_active == "1")  {
		m_proj_option2.m_auto_active = true;
	} else {
		m_proj_option2.m_auto_active = false;
	}


	m_proj_option3.m_pdoc = m_pdoc;
	m_proj_option3.m_lv_index_datei = m_pdoc->m_shop.lv_index_datei;
	m_proj_option3.m_lv_logoff   = m_pdoc->m_shop.lv_logoff;
	m_proj_option3.m_lv_haendler = m_pdoc->m_shop.lv_haendler;
	
	m_proj_option4.m_auto_download  = m_pdoc->m_shop.auto_download;
	m_proj_option4.m_auto_download_lines  = m_pdoc->m_shop.auto_download_lines;
	
	m_proj_option4.m_exp_xml     = m_pdoc->m_shop.m_exp_xml;     
	m_proj_option4.m_exp_xml_dir = m_pdoc->m_shop.m_exp_xml_dir;
	m_proj_option4.m_exp_xmltoansi = m_pdoc->m_shop.m_exp_xmltoansi;
	m_proj_option4.m_exp_csv     = m_pdoc->m_shop.m_exp_csv;     
	m_proj_option4.m_exp_csv_file= m_pdoc->m_shop.m_exp_csv_file;
	m_proj_option4.m_exp_newonly = m_pdoc->m_shop.m_exp_newonly;     

	m_proj_option5.m_pdoc = m_pdoc;
	CStatObj *p = m_pdoc->mystats.GetHead();

	m_proj_option5.m_ConnectStr  = p->mysitems.ConnectStr;
	m_proj_option5.m_maxentries  = p->mysitems.maxentries;
	m_proj_option5.m_usedatabase = p->mysitems.usedatabase;
	m_proj_option5.m_ignorehosts = p->mysitems.ignorehosts;
	m_proj_option5.m_ignorebrowser = p->mysitems.ignorebrowser;

	{
		ThreadMakeBackupData *data = new ThreadMakeBackupData;
		CUtil::GetThreadMakeBackupData(data);
		m_proj_optionen_backups.m_strBackupDir = data->strBackupDir;
		m_proj_optionen_backups.m_nBackupCount = data->nMaxBackups;
	}

	//Darstellung
	m_proj_option1.m_catcss = m_pdoc->m_shop.m_catcss;

	if (m_pdoc->m_shop.lb_default == "1") {
		m_proj_option1.m_lb_default_check = true;
	} else {
		m_proj_option1.m_lb_default_check = false;
	}
	m_proj_option1.m_lb_fetext = m_pdoc->m_shop.m_lb_fetext;

	m_proj_option1.m_nItemsperpageDefault = atoi(Cpilotini::GetProjectProfileString("cgi","itemsperpage_default"));
	m_proj_option1.m_strItemsperpageSelectable = Cpilotini::GetProjectProfileString("cgi","itemsperpage_selectable");

	m_proj_option7.m_pdoc = m_pdoc;
	m_proj_option7.m_inlinemessages  = m_pdoc->m_shop.m_bInlineMessages;

	m_proj_option8.m_index_keywords  = m_pdoc->m_shop.index_keywords;
	m_proj_option8.m_logo  = m_pdoc->m_shop.logotext;
	m_proj_option8.m_zusatz_in_mail  = m_pdoc->m_shop.zusatzinmail;

	m_proj_option9.m_xhtml = m_pdoc->m_shop.xhtmltagend;

	m_proj_option6.m_pdoc = m_pdoc;
	m_proj_option6.m_detail = m_pdoc->m_shop.def_templ_detail;
	m_proj_option6.m_verz = m_pdoc->m_shop.def_templ_verz;
	m_proj_option6.m_artikel = m_pdoc->m_shop.def_templ_produ;

	m_PgAnwend.m_edit_html = Cpilotini::GetSPilotProfileString("application","html");
	m_PgAnwend.m_edit_text = Cpilotini::GetSPilotProfileString("application","text");
	m_PgAnwend.m_edit_gif  = Cpilotini::GetSPilotProfileString("application","gif");

	if ("yes" == Cpilotini::GetSPilotProfileString("application","vedit"))
		m_PgAnwend.m_vedit = TRUE;
	else
		m_PgAnwend.m_vedit = FALSE;
	
	
	m_PgSonst.m_endungpl  = (Cpilotini::GetProjectProfileString("cgi","extension")==(CString)"pl");
	m_PgSonst.m_noliveview  = (Cpilotini::GetSPilotProfileString("liveview","status")==(CString)"off");

	
	m_PgSonst.m_ipstart  =  atoi(Cpilotini::GetProjectProfileString("admin","ipstart"));
	m_PgSonst.m_ipend  =  atoi(Cpilotini::GetProjectProfileString("admin","ipend"));

	m_PgGutschein.m_gutschein_prefix = Cpilotini::GetProjectProfileString("voucher","prefix");
	CString gutschein_minwert = Cpilotini::GetProjectProfileString("voucher","min-order-value");
	m_PgGutschein.m_gutschein_minwert.ParseCurrency(gutschein_minwert);

    m_ftpoption1.m_localweb   = m_pdoc->m_shop.m_LocalWeb;
	m_ftpoption1.m_ftpserver  = m_pdoc->m_shop.m_ftpserver;
	m_ftpoption1.m_username	  = m_pdoc->m_shop.m_username;
	m_ftpoption1.m_password	  = m_pdoc->m_shop.decrypt(m_pdoc->m_shop.m_password);
	m_ftpoption1.m_ftpwwwroot = m_pdoc->m_shop.m_ftpwwwroot;
	m_ftpoption1.m_destin     = m_pdoc->m_shop.m_destin;
	m_ftpoption1.m_passive    = m_pdoc->m_shop.ftp_passive;
	m_ftpoption1.m_usesftp    = m_pdoc->m_shop.m_usesftp;
	m_ftpoption1.m_afe        = (int) m_pdoc->m_shop.m_afe;


	m_ftpoption2.m_incr_save  = m_pdoc->m_shop.incr_save;
	m_ftpoption2.m_nopics	  = m_pdoc->m_shop.m_nopics;
	m_ftpoption2.m_noerrmsg   = m_pdoc->m_shop.m_noerrmsg;
	m_ftpoption2.m_bNoMD5	  = m_pdoc->m_shop.m_bNoMD5;
	m_ftpoption2.m_nNoMD5Size = m_pdoc->m_shop.m_nNoMD5Size;


	if (CItem::GetAttribDatatype(DN_ERGAENZ1) == CCatAttribName::INT_TEXTLONG)
		m_dboptions2.m_e1lang = TRUE;
	else
		m_dboptions2.m_e1lang = FALSE;

	if (CItem::GetAttribDatatype(DN_ERGAENZ2) == CCatAttribName::INT_TEXTLONG)
		m_dboptions2.m_e2lang = TRUE;
	else
		m_dboptions2.m_e2lang = FALSE;

	if (CItem::GetAttribDatatype(DN_ERGAENZ3) == CCatAttribName::INT_TEXTLONG)
		m_dboptions2.m_e3lang = TRUE;
	else
		m_dboptions2.m_e3lang = FALSE;

	if (CItem::GetAttribDatatype(DN_ERGAENZ4) == CCatAttribName::INT_TEXTLONG)
		m_dboptions2.m_e4lang = TRUE;
	else
		m_dboptions2.m_e4lang = FALSE;

	m_dboptions2.dra_orders= m_pdoc->m_shop.dra_orders;
	m_dboptions2.dra_user  = m_pdoc->m_shop.dra_user;
	m_dboptions2.dra_items = m_pdoc->m_shop.dra_items;
	m_dboptions2.dra_pages = m_pdoc->m_shop.dra_pages;
	m_dboptions2.dra_lists = m_pdoc->m_shop.dra_lists;
	m_dboptions2.dra_kip   = m_pdoc->m_shop.dra_kip;

	m_dboptions2.dra_address = m_pdoc->m_shop.dra_address;
	m_dboptions2.m_online_daten_einlesen = m_pdoc->m_shop.online_daten_einlesen;






	m_dboptions3.m_protokoll = m_pdoc->m_shop.m_db_protokoll;
	m_dboptions3.selected = m_pdoc->m_shop.m_db_verbose;
	m_dboptions.sel_dbvend = m_pdoc->m_shop.db_vend;
	m_dboptions.sel_dbvend_loc = m_pdoc->m_shop.db_loc_vend;

	m_dboptions.m_bwegdaten_naendern = m_pdoc->m_shop.m_bwegdaten_naendern;
	m_dboptions.m_autoprefix = m_pdoc->m_shop.bool_prefixenable;
	m_dboptions.pdoc = m_pdoc;


	m_dboptions2.pdoc = m_pdoc;

  
}

void COptionTree::ShowSheet(int sheet, BOOL initial) {

	RemoveAll();
	if (sheet == OP_PROJEKT) {
//		m_sheet.AddPage(&m_proj_option1);
//		m_sheet.AddPage(&m_proj_option2);
		m_sheet.AddPage(&m_proj_option3);
		m_sheet.AddPage(&m_proj_option4);
		m_sheet.AddPage(&m_proj_option5);
//		m_sheet.AddPage(&m_proj_option10); // Datenschutz
		m_sheet.AddPage(&m_proj_optionen_backups);
	}

	if (sheet == OP_DARSTELLUNG) {
		m_sheet.AddPage(&m_proj_option1);
		m_sheet.AddPage(&m_proj_option7);
		m_sheet.AddPage(&m_proj_option6);
		m_sheet.AddPage(&m_proj_option8);
		m_sheet.AddPage(&m_proj_option9);
	}

	if (sheet == OP_SONSTIGE) {
		m_sheet.AddPage(&m_PgAnwend);
		m_sheet.AddPage(&m_PgSonst);
		m_sheet.AddPage(&m_PgAliases);
		m_sheet.AddPage(&m_PgGutschein);
	}

	if (sheet == OP_ERSTELLEN) {
		m_sheet.AddPage(&m_ftpoption1);
		m_sheet.AddPage(&m_ftpoption2);
	}
	

	if (sheet == OP_DATENBANK) {
		m_sheet.AddPage(&m_dboptions);
		m_sheet.AddPage(&m_dboptions2);
		m_sheet.AddPage(&m_dboptions3);
	}
	
	
	if (!initial) {
		disable_selectchange = TRUE;
		m_tree.SelectItem(treeitem[sheet]);
		m_tree.SetItemState(treeitem[sheet], TVIS_BOLD  | TVIS_SELECTED, TVIS_BOLD | TVIS_SELECTED);
		SetWindowText("Optionen: " + m_tree.GetItemText(treeitem[sheet]));
		if (m_actualsheet !=  sheet)
			m_tree.SetItemState(treeitem[m_actualsheet], NULL, TVIS_BOLD  | TVIS_SELECTED);
		m_actualsheet =  sheet;
		disable_selectchange = FALSE;
	}
	if (m_sheet.GetPageCount()) {
		m_sheet.SetActivePage(0);
	}
}

void COptionTree::RemoveAll() {

	int i = m_sheet.GetPageCount();

	while (i) {
		m_sheet.RemovePage(--i);
	}
}

int COptionTree::DoModal(int pg) 
{
	m_actualsheet = pg;
	InitPages();
	ShowSheet(pg,TRUE);
	return CDialog::DoModal();
}




void COptionTree::OnSelchangedTree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (!disable_selectchange) {
		NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
		HTREEITEM t = m_tree.GetSelectedItem();
		int i;
		i = m_tree.GetItemData(t);
		ShowSheet(i);
	}
	*pResult = 0;
}

void COptionTree::OnOK() 
{
	m_PgAnwend.OnOk();
	m_PgSonst.OnOk();
	m_PgAliases.OnOk();
	m_PgGutschein.OnOk();

	
	Cpilotini::WriteSPilotProfileString("application","html",m_PgAnwend.m_edit_html);
	Cpilotini::WriteSPilotProfileString("application","text",m_PgAnwend.m_edit_text);
	Cpilotini::WriteSPilotProfileString("application","gif",m_PgAnwend.m_edit_gif);
	if ( m_PgAnwend.m_vedit) 
		Cpilotini::WriteSPilotProfileString("application","vedit","yes");
	else
		Cpilotini::WriteSPilotProfileString("application","vedit","no");
	 
	
	if (m_PgSonst.m_noliveview)
		Cpilotini::WriteSPilotProfileString("liveview","status","off");
	else
		Cpilotini::WriteSPilotProfileString("liveview","status","on");
	if (m_PgSonst.m_endungpl) {
		Cpilotini::WriteProjectProfileString("cgi","extension","pl");
		CC_iboshop ="iboshop.pl";
		m_pdoc->m_shop.iboshop.SetFilename(CC_iboshop);
	} else {
		Cpilotini::WriteProjectProfileString("cgi","extension","cgi");
		CC_iboshop ="iboshop.cgi";
		m_pdoc->m_shop.iboshop.SetFilename(CC_iboshop);
	}
	CString ip;
	ip.Format("%u",m_PgSonst.m_ipstart);
	Cpilotini::WriteProjectProfileString("admin","ipstart",ip);

	ip.Format("%u",m_PgSonst.m_ipend);
	Cpilotini::WriteProjectProfileString("admin","ipend",ip);

	m_PgGutschein.OnOk();
	Cpilotini::WriteProjectProfileString("voucher","prefix",m_PgGutschein.m_gutschein_prefix);
	CString gutschein_minwert = m_PgGutschein.m_gutschein_minwert.Format();
	Cpilotini::WriteProjectProfileString("voucher","min-order-value",gutschein_minwert);
	CItem::VoucherPrefix = m_PgGutschein.m_gutschein_prefix;


	m_proj_option2.OnOk();
	m_proj_option3.OnOk();
	m_proj_option4.OnOk();
	m_proj_option5.OnOk();
	
	m_proj_optionen_backups.OnOk();
	Cpilotini::WriteSPilotProfileString("backup","dir",m_proj_optionen_backups.m_strBackupDir);
	Cpilotini::WriteSPilotProfileString("backup","maxbackups",m_proj_optionen_backups.m_nBackupCount);

	m_proj_option1.OnOk();
	m_proj_option7.OnOk();
	m_proj_option6.OnOk();
	m_proj_option8.OnOk();
	m_proj_option9.OnOk();
	m_proj_option10.OnOk();


	m_pdoc->m_shop.xhtmltagend = m_proj_option9.m_xhtml;

	m_pdoc->m_shop.m_catcss = m_proj_option1.m_catcss;

	if (m_proj_option1.m_lb_default_check == (int) true) {
		m_pdoc->m_shop.lb_default = "1";
	} else  m_pdoc->m_shop.lb_default = "0";
    m_pdoc->m_shop.m_lb_fetext = m_proj_option1.m_lb_fetext;

	if (m_proj_option2.m_auto_hide_check == (int) true) {
		m_pdoc->m_shop.auto_hide = "1";
	} else  m_pdoc->m_shop.auto_hide = "0";
	if (m_proj_option2.m_auto_active == (int) true) {
		m_pdoc->m_shop.auto_active = "1";
	} else  m_pdoc->m_shop.auto_active = "0";

	{
		if (m_proj_option1.m_nItemsperpageDefault < 0) m_proj_option1.m_nItemsperpageDefault = 0;
		CString str = ""; str.Format("%d", m_proj_option1.m_nItemsperpageDefault);
		Cpilotini::WriteProjectProfileString("cgi", "itemsperpage_default", str);
		Cpilotini::WriteProjectProfileString("cgi", "itemsperpage_selectable", m_proj_option1.m_strItemsperpageSelectable);
	}

	m_pdoc->m_shop.index_keywords = m_proj_option8.m_index_keywords;
	m_pdoc->m_shop.logotext= m_proj_option8.m_logo;
	m_pdoc->m_shop.zusatzinmail = m_proj_option8.m_zusatz_in_mail;


	m_pdoc->m_shop.auto_download = m_proj_option4.m_auto_download;
	m_pdoc->m_shop.auto_download_lines = m_proj_option4.m_auto_download_lines;
	m_pdoc->m_shop.m_exp_xml      = m_proj_option4.m_exp_xml;
	m_pdoc->m_shop.m_exp_xml_dir  = m_proj_option4.m_exp_xml_dir;
	m_pdoc->m_shop.m_exp_csv      = m_proj_option4.m_exp_csv;
	m_pdoc->m_shop.m_exp_xmltoansi= m_proj_option4.m_exp_xmltoansi;
	m_pdoc->m_shop.m_exp_csv_file = m_proj_option4.m_exp_csv_file;
	m_pdoc->m_shop.m_exp_newonly  = m_proj_option4.m_exp_newonly;
	
	m_ftpoption1.OnOk();
	m_pdoc->m_shop.m_LocalWeb  = m_ftpoption1.m_localweb;
	m_pdoc->m_shop.m_ftpserver = m_ftpoption1.m_ftpserver;
	m_pdoc->m_shop.m_username  = m_ftpoption1.m_username;
	m_pdoc->m_shop.m_password   = m_pdoc->m_shop.crypt(m_ftpoption1.m_password);
	m_pdoc->m_shop.m_ftpwwwroot = m_ftpoption1.m_ftpwwwroot,
	m_pdoc->m_shop.m_destin     = m_ftpoption1.m_destin;

	//xxxxxxx m_proj_option_backups

	// Combobox fuer OnOffline
	CMyDialogBar *d = (CMyDialogBar*) ((CIstoolApp*)AfxGetApp())->m_wndDlgBar;
	d->initOnOffline(m_pdoc->m_shop.m_destin);

	m_pdoc->m_shop.ftp_passive  = (m_ftpoption1.m_passive == TRUE);
	m_pdoc->m_shop.m_usesftp = (m_ftpoption1.m_usesftp == TRUE);
	m_pdoc->m_shop.m_afe        = (CShop::EAutoFtpErstellen) m_ftpoption1.m_afe;

	m_ftpoption2.OnOk();
	m_pdoc->m_shop.incr_save = m_ftpoption2.m_incr_save;
	m_pdoc->m_shop.m_nopics = m_ftpoption2.m_nopics;
	m_pdoc->m_shop.m_noerrmsg = m_ftpoption2.m_noerrmsg;
	m_pdoc->m_shop.m_bNoMD5 = m_ftpoption2.m_bNoMD5;
	m_pdoc->m_shop.m_nNoMD5Size = m_ftpoption2.m_nNoMD5Size;

	m_dboptions.OnOk();
	m_dboptions2.OnOk();
	m_dboptions3.OnOk();

	m_pdoc->m_shop.m_db_protokoll = m_dboptions3.m_protokoll ;
	m_pdoc->m_shop.m_db_verbose =  m_dboptions3.selected ;
	m_pdoc->m_shop.db_vend = (CShop::db_vendor) m_dboptions.sel_dbvend ;
	m_pdoc->m_shop.db_loc_vend = (CShop::db_vendor) m_dboptions.sel_dbvend_loc ;
	m_pdoc->m_shop.bool_prefixenable = m_dboptions.m_autoprefix ;
	m_pdoc->m_shop.m_bwegdaten_naendern = m_dboptions.m_bwegdaten_naendern ;

	if (m_dboptions2.m_e1lang) {
		if (CItem::GetAttribDatatype(DN_ERGAENZ1) != CCatAttribName::INT_TEXTLONG) {
			m_pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			CItem::SetAttribDatatype(DN_ERGAENZ1,CCatAttribName::INT_TEXTLONG);
		}
	} else {
		if (CItem::GetAttribDatatype(DN_ERGAENZ1) != CCatAttribName::INT_TEXTNUM) {
			m_pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			CItem::SetAttribDatatype(DN_ERGAENZ1,CCatAttribName::INT_TEXTNUM);
		}
	}
	if (m_dboptions2.m_e2lang) {
		if (CItem::GetAttribDatatype(DN_ERGAENZ2) != CCatAttribName::INT_TEXTLONG) {
			m_pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			CItem::SetAttribDatatype(DN_ERGAENZ2,CCatAttribName::INT_TEXTLONG);
		}
	} else {
		if (CItem::GetAttribDatatype(DN_ERGAENZ2) != CCatAttribName::INT_TEXTNUM) {
			m_pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			CItem::SetAttribDatatype(DN_ERGAENZ2,CCatAttribName::INT_TEXTNUM);
		}
	}
	if (m_dboptions2.m_e3lang) {
		if (CItem::GetAttribDatatype(DN_ERGAENZ3) != CCatAttribName::INT_TEXTLONG) {
			m_pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			CItem::SetAttribDatatype(DN_ERGAENZ3,CCatAttribName::INT_TEXTLONG);
		}
	} else {
		if (CItem::GetAttribDatatype(DN_ERGAENZ3) != CCatAttribName::INT_TEXTNUM) {
			m_pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			CItem::SetAttribDatatype(DN_ERGAENZ3,CCatAttribName::INT_TEXTNUM);
		}
	}
	if (m_dboptions2.m_e4lang) {
		if (CItem::GetAttribDatatype(DN_ERGAENZ4) != CCatAttribName::INT_TEXTLONG) {
			m_pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			CItem::SetAttribDatatype(DN_ERGAENZ4,CCatAttribName::INT_TEXTLONG);
		}
	} else {
		if (CItem::GetAttribDatatype(DN_ERGAENZ4) != CCatAttribName::INT_TEXTNUM) {
			m_pdoc->m_shop.setDatenbankschema_veraendert(DB_STRUCT_CHANGE_USERDEFFIELDS);
			CItem::SetAttribDatatype(DN_ERGAENZ4,CCatAttribName::INT_TEXTNUM);
		}
	}
	m_pdoc->m_shop.dra_orders = m_dboptions2.dra_orders;
	m_pdoc->m_shop.dra_user   = m_dboptions2.dra_user;
	m_pdoc->m_shop.dra_items  = m_dboptions2.dra_items;
	m_pdoc->m_shop.dra_pages  = m_dboptions2.dra_pages;
	m_pdoc->m_shop.dra_lists  = m_dboptions2.dra_lists;
	m_pdoc->m_shop.dra_kip	  = m_dboptions2.dra_kip;

	m_pdoc->m_shop.dra_address = m_dboptions2.dra_address;
	m_pdoc->m_shop.online_daten_einlesen = m_dboptions2.m_online_daten_einlesen;




	CDialog::OnOK();
}
