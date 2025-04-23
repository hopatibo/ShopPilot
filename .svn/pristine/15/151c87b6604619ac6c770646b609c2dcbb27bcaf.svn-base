// FindReplaceItems.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include ".\findreplaceitems.h"
#include "catobj.h"
#include "catattrib.h"
#include "istooldoc.h"
#include "AutoGenImage.h"


// CFindReplaceItems-Dialogfeld

IMPLEMENT_DYNAMIC(CFindReplaceItems, CDialog)
CFindReplaceItems::CFindReplaceItems(CItemList* pItems,
									 bool bAllItems, CIstoolDoc* pDoc,
									 CWnd* pParent /*=NULL*/)
	: CDialog(CFindReplaceItems::IDD, pParent)
	, m_strSearchterm(_T(""))
	, m_strReplaceterm(_T(""))
	, m_bEmptyfields(FALSE)
	, m_bCaseSensitive(FALSE)
	, m_iSelection(0)
	, m_bSetAlways(FALSE)
	, m_bMultireplace(FALSE)
	, m_bSubstr(FALSE)
	, m_use_variants(FALSE)
	, m_onlyvariants(FALSE)
{
	m_pItems = pItems;
	m_iSelection = bAllItems;
	m_pDoc = pDoc;
}

CFindReplaceItems::~CFindReplaceItems()
{
}

void CFindReplaceItems::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_SEARCHTERM, m_strSearchterm);
	DDX_Text(pDX, IDC_EDIT_REPLACETERM, m_strReplaceterm);
	DDX_Control(pDX, IDC_COMBO_FIELDS, m_comboFields);
	DDX_Check(pDX, IDC_CHECK_EMPTYFIELDS, m_bEmptyfields);
	DDX_Check(pDX, IDC_CHECK_CASESENSITIVE, m_bCaseSensitive);
	DDX_Radio(pDX, IDC_RADIO_SELECTION, m_iSelection);
	DDX_Check(pDX, IDC_CHECK_SETALWAYS, m_bSetAlways);
	DDX_Check(pDX, IDC_CHECK_MULTIREPLACE, m_bMultireplace);
	DDX_Check(pDX, IDC_CHECK_SUBSTR, m_bSubstr);
	DDX_Check(pDX, IDC_USEVARIANTS, m_use_variants);
	DDX_Check(pDX, IDC_ONLYVARIANTS, m_onlyvariants);
}


BEGIN_MESSAGE_MAP(CFindReplaceItems, CDialog)
	
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_CHECK_SETALWAYS, OnBnClickedCheckSetalways)
	ON_BN_CLICKED(IDC_CHECK_SUBSTR, OnBnClickedCheckSubstr)
	ON_WM_HELPINFO()
END_MESSAGE_MAP()


// CFindReplaceItems-Meldungshandler

BOOL CFindReplaceItems::OnInitDialog()
{
	CDialog::OnInitDialog();

	/* Wenn keine Auswahl vorhanden, diese Option sperren */
	if (!m_pItems->GetCount()) {
		CWnd* pwnd = GetDlgItem(IDC_RADIO_SELECTION);
		pwnd->EnableWindow(0);
		m_iSelection = 1;
	}

	// Standardfelder
	int iIndex = m_comboFields.InsertString(0, "Beschreibung");
	m_comboFields.InsertString(++iIndex, "Zusatztext");
	m_comboFields.InsertString(++iIndex, "Ergänzung 1");
	m_comboFields.InsertString(++iIndex, "Ergänzung 2");
	m_comboFields.InsertString(++iIndex, "Ergänzung 3");
	m_comboFields.InsertString(++iIndex, "Ergänzung 4");
	m_comboFields.InsertString(++iIndex, "Artikelbild");
	m_comboFields.InsertString(++iIndex, "Detailbeschreibung");
	m_comboFields.InsertString(++iIndex, "Detailvorlage");
	m_comboFields.InsertString(++iIndex, "Detailbild");

	// Kann bei Varianten immer durchsucht werden.
	m_variantcols.AddTail("Beschreibung");

	// Benutzerdefinierte Felder Item
    POSITION pos = CItem::extra_attrib_name.GetHeadPosition();
	while (pos) {  // erstes CItem holen
		CCatAttribName *an = CItem::extra_attrib_name.GetAt(pos);
		if (an->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
			CString colname = an->name;
			if (an->use_in_subitems) {
				m_variantcols.AddTail(colname);
			}
			m_comboFields.InsertString(-1, colname);
		}
		CItem::extra_attrib_name.GetNext(pos);
	}

	m_comboFields.SetCurSel(0);

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}
void CFindReplaceItems::OnBnClickedOk()
{
	// Ersetzung durchführen
	Replace();

	OnOK();
}

void CFindReplaceItems::Replace(void)
{
	UpdateData();

	int iCount = 0;
	int iCountSub = 0;
	
	BOOL bProcessVariants = m_use_variants;
	CString strFieldName = "";
	int iField = m_comboFields.GetCurSel();
	m_comboFields.GetLBText(iField, strFieldName);

	if (0 != m_iSelection) { /* in alle */	
		m_pItems->RemoveAll();
		m_pItems = &m_pDoc->myitems;
	}

	//if (m_variantcols.Find(strFieldName)) {
	//	if (AfxMessageBox("Möchten Sie die Ersetzung auch in den Varianten durchführen?", MB_YESNO | MB_ICONQUESTION) == IDYES) {
	//		bProcessVariants = TRUE;
	//	}
	//}
	

	POSITION pos = m_pItems->GetHeadPosition();
	while (pos) {
		CItem* it = m_pItems->GetAt(pos);
		

		CObList objs; 
		if (!m_onlyvariants) {
			objs.AddTail(it);
		}
		if (bProcessVariants || m_onlyvariants) {
			CSubItem* pSubItem = it->GetSubItem();
			while (pSubItem) {
				objs.AddTail(pSubItem);
				pSubItem = pSubItem->GetNext();
			}
		}

		POSITION obpos = objs.GetHeadPosition();
		while (obpos) {

			CObject* pObj = objs.GetAt(obpos);
		
			CString strComp = GetItemVal(pObj);
			CString strCompOrg = strComp;

			/*TRACE("***1 (%p, [%s]: %s)\n", 
				pObj, 
				((pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) ? "SUBITEM" : "ITEM" ),
				strComp
			);*/

			BOOL bDoReplace = FALSE;
			CString strReplaceWith = "";
			
			if ((strComp.IsEmpty() && m_bEmptyfields) || m_bSetAlways) {
				bDoReplace = TRUE;
				strReplaceWith = m_strReplaceterm;
			} else {
				if (m_bCaseSensitive) { 
					if (!m_bSubstr) {
						/* Case sensitive, Ganze Wörter */
						if (strComp.Compare(m_strSearchterm) == 0) {
							bDoReplace = TRUE;
							strReplaceWith = m_strReplaceterm;
						}
					} else {
						/* Case sensitive, Teilwörter */
						int ipos = strComp.Find(m_strSearchterm);
						if (!m_strSearchterm.GetLength() && strComp.GetLength()) ipos = -1;
						while (ipos != -1) {
							strComp.Delete(ipos, m_strSearchterm.GetLength());
							strComp.Insert(ipos, m_strReplaceterm);
							if (!m_bMultireplace) ipos = -1;
							else ipos = strComp.Find(m_strSearchterm, ipos + m_strReplaceterm.GetLength() +1);
						}

						if (strCompOrg != strComp) {
							bDoReplace = TRUE;
							strReplaceWith = strComp;
						}
					}
				} else {
					if (!m_bSubstr) {
						/* Case INsensitive, Ganze Wörter */
						if (strComp.CompareNoCase(m_strSearchterm) == 0) {
							bDoReplace = TRUE;
							strReplaceWith = m_strReplaceterm;
						}
					} else {
						/* Case INsensitive, Teilwörter */
						CString _strComp = strComp;
						CString _strSearch = m_strSearchterm;
						_strComp.MakeLower();
						_strSearch.MakeLower();

						int ipos = _strComp.Find(_strSearch);
						if (!_strSearch.GetLength() && _strComp.GetLength()) ipos = -1;
						while (ipos != -1) {
							strComp.Delete(ipos, m_strSearchterm.GetLength());
							strComp.Insert(ipos, m_strReplaceterm);
							// Damit die Mehrfachsuche funktioniert
							_strComp.Delete(ipos, m_strSearchterm.GetLength());
							_strComp.Insert(ipos, m_strReplaceterm);
							if (!m_bMultireplace) ipos = -1;
							else ipos = _strComp.Find(m_strSearchterm, ipos + m_strReplaceterm.GetLength() +1);
						}
						
						if (strCompOrg != strComp) {
							bDoReplace = TRUE;
							strReplaceWith = strComp;
						}
					}
				}
			}

			if (bDoReplace) {

				/*TRACE("***2 (%p, [%s]: %s)\n", 
					pObj, 
					((pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) ? "SUBITEM" : "ITEM" ),
					strReplaceWith
				);*/

				SetItemVal(pObj, strReplaceWith);
				if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CItem)) {
					iCount++;
				} else {
					iCountSub++;
				}
			}

			objs.GetNext(obpos);

		}
		m_pItems->GetNext(pos);
	}

	CString output = "";
	output.Format("%d Artikel und %d Varianten aktualisiert.", iCount, iCountSub);
	AfxMessageBox(output, MB_ICONINFORMATION);
}

// Hello world2
CString CFindReplaceItems::GetItemVal(CObject* pObj /* CItem | CSubItem */)
{
	UpdateData();
	int iField = m_comboFields.GetCurSel();

	if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CItem)) {
		CItem* pItem = (CItem*) pObj;
		switch (iField) {
			case 0: {	return (CString(pItem->GetDescription())); }	
			case 1: {	return pItem->GetZText(); }
			case 2: {	return pItem->GetErgaenz1(); }
			case 3: {	return pItem->GetErgaenz2(); }
			case 4: {	return pItem->GetErgaenz3(); }
			case 5: {	return pItem->GetErgaenz4(); }
			case 6: {	return pItem->GetPicture(); }
			case 7: {	return pItem->GetDetailText(); }
			case 8: {	return pItem->GetTemplate(); }
			case 9: {	return pItem->GetDetailPicture(); }
		}

		/* Benutzerdef. Felder */
		CString strFieldName;
		m_comboFields.GetLBText(iField, strFieldName);

		POSITION pos = pItem->extra_attrib_data.GetHeadPosition();
		while (pos) {  // erstes CItem holen
			CCatAttribData *data = pItem->extra_attrib_data.GetAt(pos);
			if (data->np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (data->np->name.Compare(strFieldName) == 0) {
					return data->GetValue();
				}
			}
			pItem->extra_attrib_data.GetNext(pos);
		}
	} else if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
		CSubItem* pSubItem = (CSubItem*) pObj;

		if (iField == 0) return (CString(pSubItem->GetDescription()));

		/* Benutzerdef. Felder */
		CString strFieldName;
		m_comboFields.GetLBText(iField, strFieldName);

		POSITION pos = pSubItem->extra_attrib_data.GetHeadPosition();
		while (pos) {  // erstes CItem holen
			CCatAttribData *data = pSubItem->extra_attrib_data.GetAt(pos);
			if (data->np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (data->np->name.Compare(strFieldName) == 0) {
					return data->GetValue();
				}
			}
			pSubItem->extra_attrib_data.GetNext(pos);
		}

	} else {
		ASSERT(0); // Ungültiges Objekt übergeben
	}

	return CString();
}

void CFindReplaceItems::SetItemVal(CObject* pObj /* CItem | CSubItem */, CString newVal)
{
	UpdateData();
	int iField = m_comboFields.GetCurSel();

	if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CItem)) {
		CItem* pItem = (CItem*) pObj;
		switch (iField) {
			case 0: {	pItem->setDescription(newVal); return; }	
			case 1: {	pItem->SetZText(newVal); return; }
			case 2: {	pItem->SetErgaenz1(newVal); return; }
			case 3: {	pItem->SetErgaenz2(newVal); return; }
			case 4: {	pItem->SetErgaenz3(newVal); return; }
			case 5: {	pItem->SetErgaenz4(newVal); return; }
			case 6: {	pItem->setPicture(newVal); CAutoGenImageUtil::updateAutoGenImages(pItem, pISTOOLDOC); return; }
			case 7: {	pItem->SetDetailText(newVal); return; }
			case 8: {	pItem->SetTemplate(newVal); return; }
			case 9: {	pItem->SetDetailPicture(newVal); CAutoGenImageUtil::updateAutoGenImages(pItem, pISTOOLDOC); return; }
		}

		/* Benutzerdef. Felder */
		CString strFieldName;
		m_comboFields.GetLBText(iField, strFieldName);

		POSITION pos = pItem->extra_attrib_data.GetHeadPosition();
		while (pos) {  // erstes CItem holen
			CCatAttribData *data = pItem->extra_attrib_data.GetAt(pos);
			if (data->np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (data->np->name.Compare(strFieldName) == 0) {
					data->SetValue(newVal, pItem);
					CAutoGenImageUtil::updateAutoGenImages(pItem, pISTOOLDOC);
					return;
					//return data->GetValue();
				}
			}
			pItem->extra_attrib_data.GetNext(pos);
		}

		
	} else if (pObj->GetRuntimeClass() == RUNTIME_CLASS(CSubItem)) {
		CSubItem* pSubItem = (CSubItem*) pObj;

		if (iField == 0) { pSubItem->setDescription(newVal); return; }	

		/* Benutzerdef. Felder */
		CString strFieldName;
		m_comboFields.GetLBText(iField, strFieldName);

		POSITION pos = pSubItem->extra_attrib_data.GetHeadPosition();
		while (pos) {  // erstes CItem holen
			CCatAttribData *data = pSubItem->extra_attrib_data.GetAt(pos);
			if (data->np->datatype < CCatAttribName::BDD_DTYPE::BDD_MAX) {
				if (data->np->name.Compare(strFieldName) == 0) {
					data->SetValue(newVal, pSubItem);
					CAutoGenImageUtil::updateAutoGenImages(pSubItem, pISTOOLDOC);
					return;
					//return data->GetValue();
				}
			}
			pSubItem->extra_attrib_data.GetNext(pos);
		}

		
	} else {
		ASSERT(0); // Ungültiges Objekt übergeben
	}
}

void CFindReplaceItems::OnBnClickedCheckSetalways()
{
	UpdateData();
	/* Wenn "immer setzen" aktiv, werden alle Suchen-relevanten Optionen ausgeblendet */
	bool bEnable = !m_bSetAlways;
    CWnd* pwnd1 = GetDlgItem(IDC_EDIT_SEARCHTERM);
	CWnd* pwnd2 = GetDlgItem(IDC_CHECK_EMPTYFIELDS);
	CWnd* pwnd3 = GetDlgItem(IDC_CHECK_CASESENSITIVE);
	CWnd* pwnd4 = GetDlgItem(IDC_CHECK_SUBSTR);
	CWnd* pwnd5 = GetDlgItem(IDC_CHECK_MULTIREPLACE);
	pwnd1->EnableWindow(bEnable);
	pwnd2->EnableWindow(bEnable);
	pwnd3->EnableWindow(bEnable);
	pwnd4->EnableWindow(bEnable);
	pwnd5->EnableWindow(bEnable && m_bSubstr);
}

void CFindReplaceItems::OnBnClickedCheckSubstr()
{
	UpdateData();
	BOOL bEnable = m_bSubstr;
    CWnd* pwnd1 = GetDlgItem(IDC_CHECK_MULTIREPLACE);
	pwnd1->EnableWindow(bEnable);
}

BOOL CFindReplaceItems::OnHelpInfo(HELPINFO* pHelpInfo)
{
	// This method does all the work
	ShowContextHelp(CWnd::FromHandle((HWND)pHelpInfo->hItemHandle), pHelpInfo->MousePos, pHelpInfo->iCtrlId);

	return CDialog::OnHelpInfo(pHelpInfo);
}

void CFindReplaceItems::ShowContextHelp(CWnd* pWnd, POINT pt, int iCtrlID) {
	CString s = "";

	if (iCtrlID == IDC_CHECK_SETALWAYS) 
		s = "Falls aktiviert erfolgt das Setzen des Feldes unabhängig von der Suche.\n\
Es wird dabei immer das komplette Feld ersetzt!";
	else if (iCtrlID == IDC_CHECK_EMPTYFIELDS)
		s = "Falls aktiviert wird die Ersetzung nicht nur bei Treffern,\n\
sondern auch bei alle leeren Felder durchgeführt";
	else if (iCtrlID == IDC_CHECK_SUBSTR) 
		s = "Der Suchbegriff muss nicht dem kompletten Feldinhalt entsprechen,\n\
sondern nur ein Teil davon sein.\n\
Es wird weiterhin ausschliesslich der erste gefundene Suchbegriff ersetzt\n\
und nicht das komplette Artikelfeld überschrieben.";
	else if (iCtrlID == IDC_CHECK_MULTIREPLACE) 
		s = "Alle in einem Artikelfeld gefundenen Suchbegriffe werden ersetzt";
	else if (iCtrlID == IDC_EDIT_SEARCHTERM) 
		s = "Der Suchbegriff";
	else if (iCtrlID == IDC_EDIT_REPLACETERM) 
		s = "Der Ersetzungsbgriff";
	else if (iCtrlID == IDC_COMBO_FIELDS) 
		s = "Das Artikelfeld das durchsucht werden soll";
	else if (iCtrlID == IDC_CHECK_CASESENSITIVE) 
		s = "Falls aktiviert, erfolgt die Suche unter Berücksichtigung der Gross-/Kleinschreibung";
	
	HH_POPUP hPop;					// HTML Help popup structure
	memset(&hPop, 0, sizeof(hPop));			// Initialize structure to NULLs
	hPop.cbStruct         = sizeof(hPop);		// Set size of structure
	hPop.clrBackground    = RGB(255, 255, 208);	// Yellow background color
	hPop.clrForeground    = -1;			// Font color
	hPop.rcMargins.left   = -1;
	hPop.rcMargins.bottom = -1;
	hPop.rcMargins.right  = -1;
	hPop.rcMargins.top	  = -1;
	hPop.pt               = pt;
	hPop.pszText          = s;			// Message from String Table
	hPop.pszFont          = NULL;			// Font
	hPop.idString		  = NULL;

	try {
		::HtmlHelp(pWnd->GetSafeHwnd(), NULL, HH_DISPLAY_TEXT_POPUP, (DWORD)&hPop);
	} catch (...) {
	
	}	
}
