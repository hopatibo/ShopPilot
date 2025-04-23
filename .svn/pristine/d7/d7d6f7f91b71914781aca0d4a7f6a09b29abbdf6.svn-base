// AListEditPage_simple.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include ".\alisteditpage_simple.h"
#include "alisteditsheet.h"
#include "dyndialogex.h"




// CAListEditPage_simple-Dialogfeld

IMPLEMENT_DYNAMIC(CAListEditPage_simple, CPropertyPage)
CAListEditPage_simple::CAListEditPage_simple(CAListEditSheet *pSheet)
	: CPropertyPage(CAListEditPage_simple::IDD)
{
	m_pSheet = pSheet;
}

CAListEditPage_simple::~CAListEditPage_simple()
{
}

void CAListEditPage_simple::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ALISTDATA, m_ctrlListData);
	DDX_Control(pDX, IDC_ALISTS, m_ctrlListItems);
}


BEGIN_MESSAGE_MAP(CAListEditPage_simple, CPropertyPage)
	ON_BN_CLICKED(IDC_BTN_ADD_LIST, OnBnClickedBtnAddList)
	ON_BN_CLICKED(IDC_BTN_DEL_LIST, OnBnClickedBtnDelList)
	ON_BN_CLICKED(IDC_BTN_ADD_DATA, OnBnClickedBtnAddData)
	ON_BN_CLICKED(IDC_BTN_DEL_DATA, OnBnClickedBtnDelData)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_ALISTS, OnLvnItemchangedAlists)
	ON_NOTIFY(LVN_ITEMCHANGING, IDC_ALISTS, OnLvnItemchangingAlists)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_ALISTDATA, OnLvnItemchangedAlistdata)
	ON_NOTIFY(LVN_KEYDOWN, IDC_ALISTS, OnLvnKeydownAlists)
END_MESSAGE_MAP()


// CAListEditPage_simple-Meldungshandler

// Neue Liste anlegen
void CAListEditPage_simple::OnBnClickedBtnAddList()
{
	CString strEditBuf(_T(""));
	CDynDialogEx dlg(this);		//create the dynamic dialog, using this as parent window
	dlg.SetWindowTitle(_T("Name der neuen Liste"));
	CRect rect = CRect(5,5,165,17);
	dlg.AddDlgControl(_T("EDIT"), _T(""), 
		STYLE_EDIT, 
		EXSTYLE_EDIT, 
		&rect, 
		(void*)&strEditBuf);
	if (dlg.DoModal() == IDOK) {
		if (strEditBuf.GetLength()) {
			BOOL bDouble = FALSE;

			// Prüfen, ob Liste mit diesem Namen schon existiert
			POSITION pos = m_pSheet->m_listWork.GetHeadPosition();
			while (pos) {
				CString strTemp = m_pSheet->m_listWork.GetAt(pos)->GetIdNr();
				if (!strTemp.CompareNoCase(strEditBuf)) { 
					bDouble = TRUE;
					break;
				}
				m_pSheet->m_listWork.GetNext(pos);
			}

			if (bDouble) {
				AfxMessageBox("Liste '" + strEditBuf + "' ist schon vorhanden");
			} else {
				CAList *pNew = new CAList();
				m_pSheet->m_listWork.AddTail(pNew);
				pNew->setIdNr(strEditBuf);
				pNew->setDescription("");
				int index = m_ctrlListItems.InsertItem(m_ctrlListItems.GetItemCount(), strEditBuf);
				m_ctrlListItems.SetItemData(index, (DWORD) pNew);
				m_ctrlListItems.SetItemState(index, LVIS_SELECTED, LVIS_SELECTED);
			}
		}
	}
	EnableDataBtns();
}

// Selektierte Liste löschen
void CAListEditPage_simple::OnBnClickedBtnDelList()
{
	CAList* pList = NULL;
	POSITION pos = m_ctrlListItems.GetFirstSelectedItemPosition();
	int iItem = -1;
	if (pos) {
		iItem = m_ctrlListItems.GetNextSelectedItem(pos);
		pList = (CAList*) m_ctrlListItems.GetItemData(iItem);
	}

	if (pList) {
		// Prüfen, ob Liste noch bei Artikeln eingetragen ist
		BOOL bFound = m_pSheet->CheckItemsOnListDeletion(pList->GetIdNr());

		if (!bFound) {
			AfxMessageBox("Diese Liste wird noch verwendet!\nBitte tragen Sie die Liste zunächst aus den im Suchergebnis angezeigten Artikeln aus.");
			return;
		}

		pos = m_pSheet->m_listWork.GetHeadPosition();
		while (pos) {
			if (pList == m_pSheet->m_listWork.GetAt(pos)) {
				m_pSheet->m_listWork.RemoveAt(pos);
				delete pList;
				break;
			}
			m_pSheet->m_listWork.GetNext(pos);
		}
	}

	OnSetActive();

	if (iItem >= 0) {
		if (m_ctrlListItems.GetItemCount() > 0) {
			if (iItem >= m_ctrlListItems.GetItemCount()) {
				iItem = m_ctrlListItems.GetItemCount();
			}
			m_ctrlListItems.SetItemState(iItem, LVIS_SELECTED, LVIS_SELECTED);
			m_ctrlListItems.SetItemState(iItem, LVIS_FOCUSED, LVIS_FOCUSED);
		}
	}
}

// Neuen Wert für selektierte Liste anlegen
void CAListEditPage_simple::OnBnClickedBtnAddData()
{
	int iItem = m_ctrlListData.InsertItem(m_ctrlListData.GetItemCount(), "neu");
	m_ctrlListData.SetItemText(iItem, 1, "");
	m_ctrlListData.SetItemState(iItem, LVIS_SELECTED, LVIS_SELECTED);
	SaveCurrentList();
}

// selektierten Wert für selektierte Liste löschen
void CAListEditPage_simple::OnBnClickedBtnDelData()
{
	POSITION pos = m_ctrlListData.GetFirstSelectedItemPosition();
	if (pos) {
		int iItem = m_ctrlListData.GetNextSelectedItem(pos);
		m_ctrlListData.DeleteItem(iItem);
	}
	SaveCurrentList();
}

BOOL CAListEditPage_simple::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	CRect rectItems, rectData;
	m_ctrlListItems.GetWindowRect(&rectItems);
	m_ctrlListData.GetWindowRect(&rectData);

	m_ctrlListItems.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_ctrlListItems.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);
	m_ctrlListItems.InsertColumn(0, "Liste", LVCFMT_LEFT, rectItems.Width()-4);
	
	m_ctrlListData.ModifyStyle(0, LVS_SHOWSELALWAYS);
	m_ctrlListData.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_FLATSB);
	m_ctrlListData.InsertColumn(0, "Wert", LVCFMT_LEFT, rectData.Width()-90);
	m_ctrlListData.InsertColumn(1, "Artikelnummerergänzung", LVCFMT_LEFT, 90-4);

	EnableDataBtns();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CAListEditPage_simple::OnLvnItemchangedAlists(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	m_ctrlListData.DeleteAllItems();

	if (pNMLV->uNewState > 0) {
		int index = pNMLV->iItem;
		
		// Listenobjekt holen
		CAList* al = (CAList*) m_ctrlListItems.GetItemData(index);
		CString listdata = al->GetDescription();
		
		int iItem = 0;
		int i = 0;
		// Listenwerte aufsplitten und als einzelne Einträge in ListCtrl darstellen
		do {
			CString strItem = listdata.Tokenize(",",i);
			if (strItem.GetLength()) {
				int j = 0;
				CString strBez = strItem.Tokenize(":",j);
				CString strErg = "";
				if (j > 0) {
					strErg = strItem.Tokenize(":",j);
				}
				m_ctrlListData.InsertItem(iItem, strBez);
				m_ctrlListData.SetItemText(iItem, 1, strErg);
				iItem++;
			}

		} while (i > 0);
	}

	EnableDataBtns();

	*pResult = 0;
}

void CAListEditPage_simple::OnLvnItemchangingAlists(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	
	if ((pNMLV->iItem >= 0) && (pNMLV->uNewState == 0) && (pNMLV->uOldState == 1)) {
		SaveCurrentList();
	}

	*pResult = 0;
}

// Speichern der im rechten ListCtrl dargestellten Listenwerte 
// für die links selektierte Liste
BOOL CAListEditPage_simple::SaveCurrentList()
{
	int iItem = -1;
	POSITION pos = m_ctrlListItems.GetFirstSelectedItemPosition();
	if (pos) {
		iItem = m_ctrlListItems.GetNextSelectedItem(pos);
	}

	if (iItem > -1) {
		CAList* al = (CAList*) m_ctrlListItems.GetItemData(iItem);
		if (al) {
			CString strNewDescr = "";

			// Wenn eine andere Liste gewählt wird: Daten der alten Liste speichern!
			for (int i = 0; i < m_ctrlListData.GetItemCount(); i++) {
				CString strBez = m_ctrlListData.GetItemText(i, 0);
				CString strErg = m_ctrlListData.GetItemText(i, 1);
				if (strErg.GetLength()) {
					strBez += ":" + strErg;
				}
				if (!strNewDescr.GetLength()) { strNewDescr = strBez; }
				else { strNewDescr += "," + strBez; }
			}
			al->setDescription(strNewDescr);
		}

		return TRUE;
	}
	return FALSE;
}

// PropertyPage wird ausgeblendet: Aktuelle Liste muss gespeichert werden
BOOL CAListEditPage_simple::OnKillActive()
{
	SaveCurrentList();

	return CPropertyPage::OnKillActive();
}

// PropertyPage wird eingeblendet: Beide ListCtrls neu aufbauen
BOOL CAListEditPage_simple::OnSetActive()
{
	m_ctrlListItems.DeleteAllItems();
	m_ctrlListData.DeleteAllItems();

	POSITION p = m_pSheet->m_listWork.GetHeadPosition();
	int i = 0;
	while(p) {
		CAList *al = m_pSheet->m_listWork.GetAt(p);
		//al->get
		//i = InsertAufschlag(auf, i);
		i = m_ctrlListItems.InsertItem(i, al->GetIdNr());
		m_ctrlListItems.SetItemData(i, (DWORD) al);
		i++;

		m_pSheet->m_listWork.GetNext(p);
	}
	EnableDataBtns();

	m_pSheet->m_pLastActivePage = this;

	return CPropertyPage::OnSetActive();
}

// Btns (un)sichtbar schalten in Abhängigkeit der selektiert Listeneinträge
BOOL CAListEditPage_simple::EnableDataBtns(void)
{
    BOOL bEnable_ItemsAdd = TRUE;
	BOOL bEnable_ItemsDel = FALSE;
	BOOL bEnable_DataAdd = FALSE;
	BOOL bEnable_DataDel = FALSE;

	// Liste selektiert?
	if (m_ctrlListItems.GetFirstSelectedItemPosition()) {
		bEnable_ItemsDel = TRUE;
		bEnable_DataAdd = TRUE;
	
		// Listenwert selektiert
		if (m_ctrlListData.GetFirstSelectedItemPosition()) {
			bEnable_DataDel = TRUE;
		}
	}

	GetDlgItem(IDC_BTN_ADD_DATA)->EnableWindow(bEnable_DataAdd);
	GetDlgItem(IDC_BTN_DEL_DATA)->EnableWindow(bEnable_DataDel);
	GetDlgItem(IDC_BTN_ADD_LIST)->EnableWindow(bEnable_ItemsAdd);
	GetDlgItem(IDC_BTN_DEL_LIST)->EnableWindow(bEnable_ItemsDel);

	return 0;
}

// Neuer (oder kein) Listenwert wurde selektiert: Btns (de)aktivieren
void CAListEditPage_simple::OnLvnItemchangedAlistdata(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	EnableDataBtns();
	*pResult = 0;
}

void CAListEditPage_simple::OnLvnKeydownAlists(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	
	if (pLVKeyDow->wVKey == VK_DELETE) {
		OnBnClickedBtnDelList();
	}

	*pResult = 0;
}
