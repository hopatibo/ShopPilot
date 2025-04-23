// od_tabattrib_mapping.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "od_tabselect.h"
#include "istooldoc.h"
#include "catattrib.h"
#include ".\od_tabattrib_mapping.h"
#include "DynDialogEx.h"


// od_tabattrib_mapping-Dialogfeld

//IMPLEMENT_DYNAMIC(od_tabattrib_mapping, CDialog)
od_tabattrib_mapping::od_tabattrib_mapping(
		CString dlgTitle, 
		CStringList* pCols, 
		od_selected_attrib_list* pAttribs,
		CWnd* pParent /*=NULL*/)
	: CResizeDialog(od_tabattrib_mapping::IDD, pParent)
{
	m_pDBCols = pCols;
	m_pAttribs = pAttribs;
	m_strTitle = dlgTitle;
}

od_tabattrib_mapping::~od_tabattrib_mapping()
{
}

void od_tabattrib_mapping::DoDataExchange(CDataExchange* pDX)
{
	CResizeDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_DBCOLS, m_ctrlDBCols);
	DDX_Control(pDX, IDC_LIST_ATTRIBS, m_ctrlAttribs);
}


BEGIN_MESSAGE_MAP(od_tabattrib_mapping, CResizeDialog)
	ON_BN_CLICKED(IDC_BTN_MAPTO, OnBnClickedBtnMapto)
	ON_BN_CLICKED(IDC_BTN_MAPDEL, OnBnClickedBtnMapdel)
	ON_BN_CLICKED(IDC_BTN_MAPEDIT, OnBnClickedBtnMapedit)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_DBCOLS, OnLvnItemchangedListDbcols)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ATTRIBS, OnLvnItemchangedListAttribs)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_ATTRIBS, OnNMDblclkListAttribs)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_ATTRIBS, OnLvnKeydownListAttribs)
	ON_BN_CLICKED(IDC_BTN_AUTOMAP2, OnBnClickedBtnAutomap)
	ON_BN_CLICKED(IDC_BTN_MAPDELALL, OnBnClickedBtnMapdelall)
END_MESSAGE_MAP()


// od_tabattrib_mapping-Meldungshandler

BOOL od_tabattrib_mapping::OnInitDialog()
{
	CResizeDialog::OnInitDialog();

	// Resize Verhalten der einzelnen Ctrls festlegen
	//#define SZ_RESIZE(x)		CRealRect(0,0,x,x) // resize 
	//#define SZ_REPOS(x)		CRealRect(x,x,x,x) // reposition 
	//#define SZ_HORRESIZE(x)	CRealRect(0,0,x,0) // horizontal resize
	//#define SZ_HORREPOS(x)	CRealRect(x,0,x,0) // horizontal reposition
	//#define SZ_VERRESIZE(x)	CRealRect(0,0,0,x) // vertical resize
	//#define SZ_VERREPOS(x)	CRealRect(0,x,0,x) // vertical reposition
	
	SetResize(IDC_LIST_DBCOLS,	0,0,0,1);
	SetResize(IDC_LIST_ATTRIBS, 0,0,1,1);
	
	SetResize(IDC_BTN_MAPTO,	0,0,0,0);
	SetResize(IDC_BTN_MAPDEL,	0,0,0,0);
	SetResize(IDC_BTN_MAPEDIT,	0,0,0,0);
	
	SetResize(IDOK,				SZ_REPOS(1));
	SetResize(IDCANCEL,			SZ_REPOS(1));

	m_bmpEdit.LoadBitmap(IDB_EDIT);
	m_bmpZuord.LoadBitmap(IDB_ZUWEISEN);
	m_bmpLoesch.LoadBitmap(IDB_LOESCHEN);

	/*
	((CButton*) GetDlgItem(IDC_BTN_MAPTO))->SetBitmap(HBITMAP(m_bmpZuord));
	((CButton*) GetDlgItem(IDC_BTN_MAPDEL))->SetBitmap(HBITMAP(m_bmpLoesch));
	((CButton*) GetDlgItem(IDC_BTN_MAPEDIT))->SetBitmap(HBITMAP(m_bmpEdit));
	*/

	CBitmap bm, bm1;

	// ImageListen für die beiden ListCtrls zuordnen
	m_imglist.Detach(); 
	m_imglist.Create( IDB_HAKEN, 15, 1, RGB(255,255,255) );
	bm.LoadBitmap(IDB_LEER);
	m_imglist.Add(&bm, RGB(255, 255, 255));
	bm1.LoadBitmap(IDB_SCHLUESSEL);
	m_imglist.Add(&bm1, RGB(255, 255, 255));
	m_ctrlDBCols.SetImageList( &m_imglist , LVSIL_SMALL );
	m_ctrlAttribs.SetImageList( &m_imglist , LVSIL_SMALL );

	// Listen neu ausgeben
	m_ctrlDBCols.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT);
	m_ctrlAttribs.SetExtendedStyle(LVS_EX_HEADERDRAGDROP|LVS_EX_FULLROWSELECT);

	CRect rect;
	m_ctrlDBCols.GetWindowRect(&rect);
	int iWidthDBCols = rect.Width();
	m_ctrlAttribs.GetWindowRect(&rect);
	int iWidthAttribs = rect.Width();
	
	m_ctrlDBCols.InsertColumn(0, "", LVCFMT_LEFT, 20, -1);
	m_ctrlDBCols.InsertColumn(1, "Spalte", LVCFMT_LEFT, iWidthDBCols-36-4, -1);
	//m_ctrlDBCols.InsertColumn(2, "Wert", LVCFMT_LEFT, 80, -1);

	//m_ctrlAttribs.InsertColumn(0, "Muß", LVCFMT_LEFT, 20, -1);
	m_ctrlAttribs.InsertColumn(0, "Feld", LVCFMT_LEFT, 150, -1);
	m_ctrlAttribs.InsertColumn(1, "Zugeordnet", LVCFMT_LEFT, iWidthAttribs-150-4, -1);

	buildLists();

	SetWindowText(m_strTitle);

	// Wenn kein Feld autom. zugeordnet werden kann: Btn deaktivieren
	if (!automapFields(TRUE)) {
		GetDlgItem(IDC_BTN_AUTOMAP)->EnableWindow(FALSE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void od_tabattrib_mapping::buildLists() {
	buildListDBCols();
	buildListAttribs();
	updateCheckboxes();
	updateButtons();
}

void od_tabattrib_mapping::buildListDBCols() {
	BOOL bFirstInit = TRUE;
	if (m_ctrlDBCols.GetItemCount()) bFirstInit = FALSE;
	
	int index = 0;
	POSITION pos = m_pDBCols->GetHeadPosition();
	while (pos) {
		CString strCol = m_pDBCols->GetAt(pos);
		if (bFirstInit)
			index = m_ctrlDBCols.InsertItem(index, "", -1);
		m_ctrlDBCols.SetItemText(index, 1, strCol); 
		index++;
		m_pDBCols->GetNext(pos);
	}
}

void od_tabattrib_mapping::buildListAttribs() {
	BOOL bFirstInit = TRUE;
	if (m_ctrlAttribs.GetItemCount()) bFirstInit = FALSE;
		
	int index = 0;

	POSITION pos = m_pAttribs->GetHeadPosition();
	while(pos) {
		od_selected_attrib* an = m_pAttribs->GetAt(pos);
		if (bFirstInit) {
			CString title = an->description;
			index = m_ctrlAttribs.InsertItem(index, title, -1);
		}
		m_ctrlAttribs.SetItemText(index, 1, an->name);
		m_ctrlAttribs.SetItemData(index, (DWORD)an);
		index++;
		m_pAttribs->GetNext(pos);
	}


}

void od_tabattrib_mapping::updateCheckboxes() {
	CStringList mapped;
	
	for (int i = 0; i < m_ctrlAttribs.GetItemCount(); i++) {
		od_selected_attrib* an = (od_selected_attrib*)m_ctrlAttribs.GetItemData(i);
		CString val = an->name;
		if (val) { mapped.AddTail(val); }
	}

	for (int i = 0; i < m_ctrlDBCols.GetItemCount(); i++) {
		CString col = m_ctrlDBCols.GetItemText(i, 1);
		LVITEM item;
		item.iItem = i;
		item.mask = LVIF_IMAGE;
		item.iSubItem = 0;
		m_ctrlDBCols.GetItem(&item);
		if (mapped.Find(col, NULL) != NULL) {
			item.iImage = 0;
		} else {
			item.iImage = 1;
		}
		m_ctrlDBCols.SetItem(&item);
	}
}

void od_tabattrib_mapping::updateButtons() {
	BOOL bSelCol = FALSE;
	BOOL bSelAtt = FALSE;
	BOOL bDelAtt = FALSE;
	POSITION pos = NULL;

	int selAttrib = -1;

	pos = m_ctrlDBCols.GetFirstSelectedItemPosition();
	if (-1 < m_ctrlDBCols.GetNextSelectedItem(pos)) bSelCol = TRUE;
	pos = m_ctrlAttribs.GetFirstSelectedItemPosition();
	selAttrib = m_ctrlAttribs.GetNextSelectedItem(pos);
	if (selAttrib > -1) {
		bSelAtt = TRUE;
		if (m_ctrlAttribs.GetItemText(selAttrib, 1) != "") bDelAtt = TRUE;
	}

	GetDlgItem(IDC_BTN_MAPTO)->EnableWindow(bSelCol && bSelAtt);
	GetDlgItem(IDC_BTN_MAPDEL)->EnableWindow(bDelAtt);
	GetDlgItem(IDC_BTN_MAPEDIT)->EnableWindow(bSelAtt);
}

void od_tabattrib_mapping::OnBnClickedBtnMapto()
{
	CString strCol = "";

	int iCol = m_ctrlDBCols.GetSelectionMark();
	int iAtt = m_ctrlAttribs.GetSelectionMark();
	if ((iCol == -1) || (iAtt == -1)) return;

	POSITION posCol = m_ctrlDBCols.GetFirstSelectedItemPosition();
	iCol = m_ctrlDBCols.GetNextSelectedItem(posCol);
	strCol = m_ctrlDBCols.GetItemText(iCol, 1);

	POSITION posAtt = m_ctrlAttribs.GetFirstSelectedItemPosition();
	iAtt = m_ctrlAttribs.GetNextSelectedItem(posAtt);
	od_selected_attrib* pData = (od_selected_attrib*)m_ctrlAttribs.GetItemData(iAtt);
	pData->name = strCol;
	
	buildLists();
}

void od_tabattrib_mapping::OnBnClickedBtnMapdel()
{
	int iAtt = m_ctrlAttribs.GetSelectionMark();
	if (iAtt == -1) return;

	POSITION posAtt = m_ctrlAttribs.GetFirstSelectedItemPosition();
	iAtt = m_ctrlAttribs.GetNextSelectedItem(posAtt);
	od_selected_attrib* pData = (od_selected_attrib*)m_ctrlAttribs.GetItemData(iAtt);
	pData->name = "";
	
	buildLists();
}

void od_tabattrib_mapping::OnBnClickedBtnMapedit()
{
	int iAtt = m_ctrlAttribs.GetSelectionMark();
	if (iAtt == -1) return;

	POSITION posAtt = m_ctrlAttribs.GetFirstSelectedItemPosition();
	iAtt = m_ctrlAttribs.GetNextSelectedItem(posAtt);

	CDynDialogEx dlg(this);
	dlg.SetWindowTitle(_T("Text editieren"));

	CString strEditBuf = m_ctrlAttribs.GetItemText(iAtt, 1);
	dlg.InitInputBox((void*)&strEditBuf, false /*mehrzeilig*/);
	if (dlg.DoModal() == IDOK) {
		od_selected_attrib* pData = (od_selected_attrib*)m_ctrlAttribs.GetItemData(iAtt);
		pData->name = strEditBuf;

		UpdateData(FALSE);
		this->buildLists();
	}
}

void od_tabattrib_mapping::OnLvnItemchangedListDbcols(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	updateButtons();
	*pResult = 0;
}

void od_tabattrib_mapping::OnLvnItemchangedListAttribs(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	updateButtons();
	*pResult = 0;
}

void od_tabattrib_mapping::OnNMDblclkListAttribs(NMHDR *pNMHDR, LRESULT *pResult)
{
	OnBnClickedBtnMapedit();
	*pResult = 0;
}

void od_tabattrib_mapping::OnLvnKeydownListAttribs(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if (pLVKeyDow->wVKey == VK_DELETE) {
		OnBnClickedBtnMapdel();
	}
	*pResult = 0;
}

void od_tabattrib_mapping::OnBnClickedBtnAutomap()
{
	automapFields();
	buildLists();
}

int od_tabattrib_mapping::automapFields(BOOL bTestOnly) {
	// Shop-konforme Spalten autom. zuweisen
	// Zunächst die existierenden Zuordnungen löschen und dann die Werte eintragen
	int index = 0;
	int nFound = 0;

	for (int i = 0; i < m_ctrlAttribs.GetItemCount(); i++) {
		od_selected_attrib* pData = (od_selected_attrib*)m_ctrlAttribs.GetItemData(i);
		if (m_pDBCols->Find(pData->defaultcol)) {
			if (!bTestOnly)	pData->name = pData->defaultcol;
			nFound++;
		}
	}

	return nFound;
}

void od_tabattrib_mapping::OnBnClickedBtnMapdelall()
{
	for (int i = 0; i < m_ctrlAttribs.GetItemCount(); i++) {
		od_selected_attrib* pData = (od_selected_attrib*)m_ctrlAttribs.GetItemData(i);
		pData->name = "";
	}	
	buildLists();
}
