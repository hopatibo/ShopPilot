// FileImport.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "util.h"
#include "doimport.h"
#include "FileImport.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld FileImport 


FileImport::FileImport(CIstoolDoc *doc, CWnd* pParent /*=NULL*/)
	: CDialog(FileImport::IDD, pParent)
{
	//{{AFX_DATA_INIT(FileImport)
	m_impfile = _T("");
	m_trenner = _T("");
	//}}AFX_DATA_INIT
	mydoc = doc;
}


void FileImport::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(FileImport)
	DDX_Text(pDX, IDC_IMPKATALOG, m_impfile);
	DDX_CBString(pDX, IDC_TRENNCOMBO, m_trenner);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(FileImport, CDialog)
	//{{AFX_MSG_MAP(FileImport)
	ON_BN_CLICKED(IDC_VORL_AUSW, OnVorlAusw)
	ON_BN_CLICKED(ID_KATNEU, OnKatneu)
	ON_BN_CLICKED(ID_KATAKT, OnKatakt)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten FileImport 

void FileImport::OnVorlAusw() 
{
	UpdateData();
	char *filter ="Katalog Datei (*.txt;*.dbs)|*.txt;*.dbs|Alle Dateien (*.*)|*.*||";
	CFileDialog fd(TRUE,NULL,mydoc->m_shop.m_Catalog,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);
	if (fd.DoModal() == IDOK) {
		m_impfile = fd.GetFileName();
	}
	UpdateData(FALSE);
}

void FileImport::OnKatneu() 
{

	UpdateData();
	CDoImport di(mydoc);
	// gelöscht werden können nur Objektlisten, die auch wieder neu importiert werden	
	int select_deletable_parts;
	if (!(select_deletable_parts = di.TestFile(m_impfile,m_trenner))) {OnCancel();return;}

	CString notification;

	if (select_deletable_parts & IMP_ITEMS) notification += "ARTIKEL ";
	if (select_deletable_parts & IMP_PAGES) notification += "SEITEN ";
	if (select_deletable_parts & IMP_LISTS) notification += "LISTEN ";

	if (IDNO == AfxMessageBox("Diese Funktion löscht Daten ("\
+ notification + ") und importiert sie erneut.\n" +
	(CString)"Für die Aktualisierung der Daten sollten Sie die Funktion \"Aktualisieren\" wählen.\n" +
	(CString)"Sind Sie sicher, dass Sie fortfahren wollen ?",MB_YESNO|MB_ICONQUESTION)) return;
    
	di.DeleteCatalog(select_deletable_parts);

	if (!di.Import(m_impfile,m_trenner)) {OnCancel();return;}
	OnOK();
}

void FileImport::OnKatakt() 
{
	UpdateData();
	CDoImport di(mydoc);
	if (0 == di.TestFile(m_impfile,m_trenner,CDoImport::IMPORT_UPDATE )) {OnCancel();return;}
	if (0 == di.Import(m_impfile,m_trenner,CDoImport::IMPORT_UPDATE)) {OnCancel();return;}
	OnOK();
}

