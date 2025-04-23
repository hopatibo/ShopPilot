// SubCatalogNeuDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolDoc.h"
#include "SubCatalogNeuDlg.h"
#include "shop.h"
#include "pilotini.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSubCatalogNeuDlg 


CSubCatalogNeuDlg::CSubCatalogNeuDlg(CIstoolDoc *p, CSubCatalog *s, CString Titel, CWnd* pParent /*=NULL*/)
	: CDialog(CSubCatalogNeuDlg::IDD, pParent)
	, m_auto_active_newitem(FALSE)
	, m_auto_hide_page(FALSE)
	, m_auto_active_newpage(FALSE)
{
	//{{AFX_DATA_INIT(CSubCatalogNeuDlg)
	m_name = _T("");
	//}}AFX_DATA_INIT
	m_titel = Titel;
	m_pdoc =  p;
	m_pscat = s;

	// vorhandene Sprachen laden

	m_pdoc->m_shop.getLanglist(lname);



	act_lang = 0;
	// eingestellte Sprache suchen
	for (int i=0; i <= MAXLANG; ++i) {
		if (lname[i] == m_pdoc->m_shop.lang_name) {
				act_lang = i;
		}
	}

}


void CSubCatalogNeuDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSubCatalogNeuDlg)
	DDX_Text(pDX, IDC_EDIT1, m_name);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_COMBO1, m_sprache);
	DDX_Check(pDX, IDC_AUTO_ACTIVE_NEWITEM, m_auto_active_newitem);
	DDX_Check(pDX, IDC_AUTO_HIDE_PAGE, m_auto_hide_page);
	DDX_Check(pDX, IDC_AUTO_ACTIVE_NEWPAGE, m_auto_active_newpage);
}


BEGIN_MESSAGE_MAP(CSubCatalogNeuDlg, CDialog)
	//{{AFX_MSG_MAP(CSubCatalogNeuDlg)
	ON_WM_CANCELMODE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSubCatalogNeuDlg 

BOOL CSubCatalogNeuDlg::OnInitDialog() 
{
	CString name;

	CDialog::OnInitDialog();
	
	SetWindowText(m_titel);
	
	m_sprache.DeleteString(0);
	int index;
	int idxsubcat = -1;

	for (int i=MAXLANG; i >= 0; --i) {
		if (lname[i].GetLength() > 0) {
			index = m_sprache.InsertString(0,lname[i]);
			if (m_pscat->langname == lname[i])
					idxsubcat = i;
		}
	}
	if (idxsubcat >= 0) act_lang = idxsubcat;
	m_sprache.SetCurSel(act_lang);


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CSubCatalogNeuDlg::OnCancelMode() 
{
	CDialog::OnCancelMode();
	
	// TODO: Code für die Behandlungsroutine für Nachrichten hier einfügen
	
}

void CSubCatalogNeuDlg::OnOK() 
{
	int i;
	i = m_sprache.GetCurSel();
	//m_pscat->langname = lname[i];
	m_strSprache = lname[i];
	CDialog::OnOK();
}
