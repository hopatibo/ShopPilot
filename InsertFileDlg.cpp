// InsertFileDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "Util.h"
#include "IstoolDoc.h"
#include <stdio.h>
#include <process.h>
#include ".\insertfiledlg.h"
#include "pilotini.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CInsertFileDlg 



CInsertFileDlg::CInsertFileDlg(CIstoolDoc* doc, CWnd* pParent /*=NULL*/)
	: CResizeDialog(CInsertFileDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CInsertFileDlg)
	//}}AFX_DATA_INIT
	pdoc = doc;
}


void CInsertFileDlg::DoDataExchange(CDataExchange* pDX)
{
	CResizeDialog::DoDataExchange(pDX);
	//DDX_Control(pDX, IDC_LIST_FILES, m_listctrl);
}


BEGIN_MESSAGE_MAP(CInsertFileDlg, CResizeDialog)
	//{{AFX_MSG_MAP(CInsertFileDlg)
	ON_BN_CLICKED(ID_DATEI_AUSW, OnDateiAusw)
	ON_BN_CLICKED(ID_DATEI_LOESCHEN, OnDateiLoeschen)
	ON_BN_CLICKED(ID_DATEI_EDIT, OnDateiEdit)
	//}}AFX_MSG_MAP
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_FILES, OnNMDblclkListFiles)
	ON_WM_LBUTTONUP()
	ON_NOTIFY(NM_CLICK, IDC_LIST_FILES, OnNMClickListFiles)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_WM_KEYUP()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CInsertFileDlg 

void CInsertFileDlg::OnDateiAusw() 
{
	UpdateData();
	CString m_VorlagenVerz;
	m_VorlagenVerz = pdoc->m_shop.m_Catalog;

	char *filter ="Alle Dateien (*.*)|*.*||";
	CFileDialog fd(TRUE,NULL,"",OFN_HIDEREADONLY | OFN_FILEMUSTEXIST | OFN_ALLOWMULTISELECT | OFN_EXPLORER ,filter);
	
	CStringList fnames;

	TCHAR* pszFiles = new TCHAR[65535];
	fd.m_ofn.lpstrFile = pszFiles; 
	fd.m_ofn.nMaxFile = 65535; 
	pszFiles[0] = '\0';

	if (fd.DoModal() == IDOK) {
		POSITION pos = fd.GetStartPosition();
		while (pos) {
			CString temp = fd.GetNextPathName(pos);
			if (!temp.IsEmpty()) {
				fnames.AddTail(temp);
			}
		}

		int count = CUtil::xGetFile(&fnames, &m_files, m_VorlagenVerz);
		if (count > 0) {
			pdoc->SetModifiedFlag();
			CString fn = "";
			POSITION pos = m_files.GetHeadPosition();
			while (pos) {
				LVFINDINFO lv;
				lv.flags = LVFI_STRING; 
				lv.psz = m_files.GetAt(pos);
				if (m_listctrl.FindItem(&lv) == -1) {
				//if (m_dateiliste.FindString(-1, m_files.GetAt(pos)) == LB_ERR) {
					int i = m_listctrl.InsertItem(0, m_files.GetAt(pos));
					CExtFileObj * efo = new CExtFileObj();
					efo->SetFile(m_files.GetAt(pos));
					m_listctrl.SetItemText(i, 1, GetFileExtension(efo->GetFile()));
					m_listctrl.SetItemData(i,(DWORD_PTR) efo);
					pdoc->SetModifiedFlag();
					pdoc->myextfiles.AddHead(efo);
				}
				m_files.GetNext(pos);
			}
		}
		
	}
	free(pszFiles);
	UpdateBtnStates();
	UpdateData(FALSE);
}

void CInsertFileDlg::OnDateiLoeschen() 
{
	int index = GetCurSelItem();
	while (index >= 0) {
		CExtFileObj * efo = (CExtFileObj *) m_listctrl.GetItemData(index);
		CExtFileObj::RemoveExtFile(efo->GetFile());
		//efo->SetFile(""); // besser entfernen des Objekts
		m_listctrl.DeleteItem(index);
		pdoc->SetModifiedFlag();
		index = GetCurSelItem();
	}
	for (int i = 0; i < m_listctrl.GetItemCount(); i++) {
		m_listctrl.SetItemState(i, 0,LVIS_SELECTED);
	}
	//if (m_listctrl.GetItemCount() > index) m_listctrl.SetItemState(0, LVIS_SELECTED,LVIS_SELECTED);
	UpdateBtnStates();
}

void CInsertFileDlg::OnDateiEdit() 
{
	CString p,a;

	CString m_VorlagenVerz;
	m_VorlagenVerz = pdoc->m_shop.m_Catalog;

	int index = GetCurSelItem();
	if (index >= 0) {
		CExtFileObj * efo = (CExtFileObj *) m_listctrl.GetItemData(index);
		CString filename = efo->file.GetFilename();
		a = m_VorlagenVerz + "\\" + filename;
		CUtil::EditFile(a);
	}
}

BOOL CInsertFileDlg::OnInitDialog() 
{
	CResizeDialog::OnInitDialog();
	CExtFileObj * efo;
	int i = 0;

	CRect wrect;
	this->GetWindowRect(&wrect);

	CRect listrect;
	listrect.top = 5;
	listrect.bottom = listrect.top + wrect.Height() - 100;
	listrect.left = 5;
	listrect.right = listrect.left + wrect.Width() - 20;
	//m_listctrl.GetWindowRect(&r);

	DWORD dwStyle = (WS_CHILD|WS_VISIBLE|WS_BORDER|LVS_REPORT|LVS_SHOWSELALWAYS);
	m_listctrl.Create(dwStyle, listrect, this, IDC_LIST_FILES);

	m_listctrl.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT); 
	m_listctrl.IgnoreFirst = FALSE; // erstes Element nicht sortieren

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition
	SetResize(IDC_LIST_FILES, SZ_RESIZE(1));
	SetResize(ID_DATEI_EDIT, SZ_VERREPOS(1));
	SetResize(ID_DATEI_LOESCHEN, SZ_VERREPOS(1));
	SetResize(ID_DATEI_AUSW, SZ_VERREPOS(1));
	SetResize(IDOK, SZ_VERREPOS(1));

	m_listctrl.SetExtendedStyle(LVS_EX_FULLROWSELECT); 
	m_listctrl.IgnoreFirst = FALSE; // erstes Element nicht sortieren

	// Spalten einfügen
	LV_COLUMN aColumn;
	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = listrect.Width()-60-20/*Scrollbar*/;
	aColumn.pszText= "Datei";
	aColumn.iSubItem = -1;
	m_listctrl.InsertColumn(0,&aColumn);
	m_listctrl.SetColumnType(0,dtSTRING);

	aColumn.mask= LVCF_TEXT|LVCF_FMT|LVCF_SUBITEM|LVCF_TEXT|LVCF_WIDTH;
	aColumn.fmt = LVCFMT_LEFT;
	aColumn.cx  = 60;
	aColumn.pszText= "Typ";
	aColumn.iSubItem = 1;
	m_listctrl.InsertColumn(1,&aColumn);
	m_listctrl.SetColumnType(1,dtSTRING);

	// Daten eintragen
	POSITION p = pdoc->myextfiles.GetHeadPosition();
	while(p) {
		efo = pdoc->myextfiles.GetAt(p);
		if (!efo->GetFile().IsEmpty()) {
			i = m_listctrl.InsertItem(i, efo->GetFile());
			CString ext = GetFileExtension(efo->GetFile());
			m_listctrl.SetItemText(i, 1, ext);
			m_listctrl.SetItemData(i, (DWORD_PTR)efo);

			i++;
            
		}
		pdoc->myextfiles.GetNext(p);
	}

	CString tmp = Cpilotini::GetSPilotProfileString("dialogsettings", "insertfiledlg_sortcol");
	if ((tmp != "") && (tmp != "-1")) {
		int iCol = atoi(tmp);
		tmp = Cpilotini::GetSPilotProfileString("dialogsettings", "insertfiledlg_sortdir");
		if (tmp != "") {
			BOOL bSortType = atoi(tmp);

			// Sortiereinstellungen im Ctrl speichern
			((CFlatHeaderCtrl*)m_listctrl.GetHeaderCtrl())->SetSortColumn(iCol, bSortType);
			
			// Sortierung durchführen
			CSortClass csc(&m_listctrl, iCol, FALSE);
			csc.Sort((bSortType == TRUE),
				((CFlatHeaderCtrl*)m_listctrl.GetHeaderCtrl())->m_arrayColumnTyp[iCol]);
		}
	}
	
	UpdateData(FALSE);
	UpdateBtnStates();

	LoadPlacement(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

void CInsertFileDlg::SavePlacement(CWnd* pWndSaveFor) {
	CResizeDialog::SavePlacement(pWndSaveFor);

	CString rID = "";
	rID.Format("rID(%u)", GetResourceID());

	int col1 = m_listctrl.GetColumnWidth(0);
	int col2 = m_listctrl.GetColumnWidth(1);

	Cpilotini::WriteSPilotProfileString("windowpos", rID + "width_col1", col1);
	Cpilotini::WriteSPilotProfileString("windowpos", rID + "width_col2", col2);
}

void CInsertFileDlg::LoadPlacement(CWnd* pWndRestoreFor) {
	CResizeDialog::LoadPlacement(pWndRestoreFor);

	CString rID = "";
	rID.Format("rID(%u)", GetResourceID());

	CString col1 = Cpilotini::GetSPilotProfileString("windowpos", rID + "width_col1");
	CString col2 = Cpilotini::GetSPilotProfileString("windowpos", rID + "width_col2");

	if ((col1 != "") && (col2 != "")) {
		m_listctrl.SetColumnWidth(0, atoi(col1));
		m_listctrl.SetColumnWidth(1, atoi(col2));
	}
}

CString CInsertFileDlg::GetFileExtension(CString filename)
{
	int i = filename.ReverseFind('.');
	if (i < 0) return "";
	return filename.Right(filename.GetLength() - i - 1);
}

static int CALLBACK // Sortieren nach Dateiname
StrCompare(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	LVFINDINFO f1;
	LVFINDINFO f2;

	// lParamSort contains a pointer to the list view control.
	CListCtrl* pListCtrl = (CListCtrl*) lParamSort;
	f1.flags = LVFI_PARAM; f1.lParam = lParam1;
	f2.flags = LVFI_PARAM; f2.lParam = lParam2;
	
	int i1 = pListCtrl->FindItem(&f1);
	int i2 = pListCtrl->FindItem(&f2);

	CString    strItem1 = pListCtrl->GetItemText(i1, 0);
	CString    strItem2 = pListCtrl->GetItemText(i2, 0);

	return -1 * strcmp(strItem2, strItem1);
}

static int CALLBACK // Sortieren nach Dateierweiterung
StrCompareExt(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	LVFINDINFO f1;
	LVFINDINFO f2;

	// lParamSort contains a pointer to the list view control.
	CListCtrl* pListCtrl = (CListCtrl*) lParamSort;
	f1.flags = LVFI_PARAM; f1.lParam = lParam1;
	f2.flags = LVFI_PARAM; f2.lParam = lParam2;
	
	int i1 = pListCtrl->FindItem(&f1);
	int i2 = pListCtrl->FindItem(&f2);

	CString    strItem1 = pListCtrl->GetItemText(i1, 1);
	CString    strItem2 = pListCtrl->GetItemText(i2, 1);

	return -1 * strcmp(strItem2, strItem1);
}

void CInsertFileDlg::OnNMDblclkListFiles(NMHDR *pNMHDR, LRESULT *pResult)
{
	OnDateiEdit();

	*pResult = 0;
}

int CInsertFileDlg::GetCurSelItem(void)
{
	return m_listctrl.GetNextItem(-1,LVNI_SELECTED);
}

void CInsertFileDlg::UpdateBtnStates(void)
{
	int i = GetCurSelItem();
	BOOL bEnable = TRUE;
	if (i < 0) { bEnable = FALSE; }	
	GetDlgItem(ID_DATEI_EDIT)->EnableWindow(bEnable && (m_listctrl.GetSelectedCount() == 1));
	GetDlgItem(ID_DATEI_LOESCHEN)->EnableWindow(bEnable);
}
void CInsertFileDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	

	CResizeDialog::OnLButtonUp(nFlags, point);
}

void CInsertFileDlg::OnNMClickListFiles(NMHDR *pNMHDR, LRESULT *pResult)
{
	UpdateBtnStates();
	*pResult = 0;
}

void CInsertFileDlg::OnBnClickedOk()
{
	// Speichern der Sortiereinstellungen
	CRect rect;
	m_listctrl.GetWindowRect(&rect);
	
	//TRACE("CUtil::WindowPosSave: %d %d %d %d\n", rect.left, rect.top, rect.Width(), rect.Height());
	/*
	Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_x", rect.left);
	Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_y", rect.top);
	Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_dx", rect.Width());
	Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_dy", rect.Height());
	*/
	BOOL bSortType = FALSE;
    int iCol = ((CFlatHeaderCtrl*)m_listctrl.GetHeaderCtrl())->GetSortColumn(&bSortType);
	Cpilotini::WriteSPilotProfileString("dialogsettings", "insertfiledlg_sortcol", iCol);
	Cpilotini::WriteSPilotProfileString("dialogsettings", "insertfiledlg_sortdir", bSortType);

	SavePlacement(this);

	return CResizeDialog::OnOK();
}



BOOL CInsertFileDlg::PreTranslateMessage( MSG* pMsg)
{
	if( pMsg->message == WM_KEYUP) {
    // key pressed in edit box pMsg members have the info you want.
		if (pMsg->wParam  == 46) { // Delete Key
			OnDateiLoeschen();
		}
	}
    return  CResizeDialog::PreTranslateMessage( pMsg);
}