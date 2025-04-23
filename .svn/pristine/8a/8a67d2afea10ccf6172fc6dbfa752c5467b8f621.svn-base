// FilesMissingDlg.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "FilesMissingDlg.h"
#include ".\filesmissingdlg.h"


// CFilesMissingDlg-Dialogfeld

IMPLEMENT_DYNAMIC(CFilesMissingDlg, CDialog)
CFilesMissingDlg::CFilesMissingDlg(CStringList* missingfiles, CWnd* pParent /*=NULL*/)
	: CDialog(CFilesMissingDlg::IDD, pParent)
{
	m_missingfiles = missingfiles;
}

CFilesMissingDlg::~CFilesMissingDlg()
{
}

void CFilesMissingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_list);
}


BEGIN_MESSAGE_MAP(CFilesMissingDlg, CDialog)
	
END_MESSAGE_MAP()


// CFilesMissingDlg-Meldungshandler

BOOL CFilesMissingDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// ListCtrl neu aufbauen
	CBitmap bm;
	bm.LoadBitmap(IDB_IMAGELIST);
	m_ImgList.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	m_ImgList.Add(&bm, RGB(255,255,255));
	CBitmap bm2;
	bm2.LoadBitmap(IDB_IMAGELISTSUB);
	m_ImgListEx.Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
	m_ImgListEx.Add(&bm2, RGB(255,255,255));

	for (int i = 0; i < m_ImgListEx.GetImageCount(); i++) {
		m_ImgList.Add(m_ImgListEx.ExtractIcon(i));
	}

	m_list.SetImageList(&m_ImgList, LVSIL_SMALL);

	m_list.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
	m_list.IgnoreFirst = TRUE; // erstes Element nicht sortieren
	
	m_list.InsertColumn(0, "Artikel- / Seitennr.", LVCFMT_LEFT, 100, -1);
	m_list.InsertColumn(1, "Beschreibung", LVCFMT_LEFT, 300, -1);
	m_list.InsertColumn(2, "Datei", LVCFMT_LEFT, 200, -1);

	// Und direkt die nicht gefundenen Dateien ausgeben
	POSITION pos = m_missingfiles->GetHeadPosition();
	while (pos) {
		CString file = m_missingfiles->GetAt(pos);
		m_list.FindObjWithFile(file);
		m_missingfiles->GetNext(pos);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

