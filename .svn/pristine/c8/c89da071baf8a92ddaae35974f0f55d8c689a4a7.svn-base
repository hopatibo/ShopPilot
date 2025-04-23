// DlgSubcatTemplatesFromDir.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "DlgSubcatTemplatesFromDir.h"
#include ".\dlgsubcattemplatesfromdir.h"
#include "dirdialog.h"
#include "istooldoc.h"
#include "catattrib.h"


// CDlgSubcatTemplatesFromDir-Dialogfeld

IMPLEMENT_DYNAMIC(CDlgSubcatTemplatesFromDir, CDialog)
CDlgSubcatTemplatesFromDir::CDlgSubcatTemplatesFromDir(CIstoolDoc* pDoc, CWnd* pParent /*=NULL*/)
	: CDialog(CDlgSubcatTemplatesFromDir::IDD, pParent)
	, m_detailtempl(FALSE)
{
	m_pDoc = pDoc;
}

CDlgSubcatTemplatesFromDir::~CDlgSubcatTemplatesFromDir()
{
}

void CDlgSubcatTemplatesFromDir::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_DETAILTEMPL, m_detailtempl);
}


BEGIN_MESSAGE_MAP(CDlgSubcatTemplatesFromDir, CDialog)
	ON_BN_CLICKED(IDC_BTN_SEARCH_DIR, OnBnClickedBtnSearchDir)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgSubcatTemplatesFromDir-Meldungshandler

void CDlgSubcatTemplatesFromDir::OnBnClickedBtnSearchDir()
{
	CDirDialog dlg("Bitte wählen Sie das Verzeichnis, das die Vorlagen enthält:");
	dlg.m_strInitDir = m_pDoc->m_shop.m_Catalog;
	if (int tmp = dlg.DoBrowse()) {
		CString dir = dlg.m_strPath;
		if (dir.Find(m_pDoc->m_shop.m_Catalog) == 0) {
			dir.Delete(0, m_pDoc->m_shop.m_Catalog.GetLength()+1);
			GetDlgItem(IDC_EDIT_DIR)->SetWindowText(dir);
		}
	}
}

int CDlgSubcatTemplatesFromDir::setTemplate(CPage* pPage, CString dir, int nTemplateID /*1 | 2 | 3*/, CString &errOut) {
	// Eingetragene Vorlagen (Hauptkat)
	CString templ = "";
	CString newtempl = "";

	if (nTemplateID == 1) {
		templ = pPage->GetTemplate();
	} else {
		if (nTemplateID == 2)		templ = pPage->GetPicture();
		else if (nTemplateID == 3)	templ = pPage->GetIcon();
		
		// Zweite/Dritte Vorlage... Gültig wenn mit Endung html oder htm
		int index = templ.ReverseFind('.');
		if (index > -1) {
			CString ext = templ;
			ext.Delete(0, index);
			if (ext.CompareNoCase(".htm") && (ext.CompareNoCase(".html")) ) { 
				// Ungültige Endung. Wahrscheinlich ein Bild.
				templ = ""; 
			} 
		}
	}
	
	templ.Replace('/', '\\');
	
	// Name des Unterverzeichnisses entfernen
	// Weitere Unterverzeichnisse darunter bleiben jedoch erhalten
	int index = templ.Find('\\');
	if (index > -1) {
		templ.Delete(0, index+1);
	}
	
	// Gültige 1. Vorlage?
	if (templ.GetLength() > 2) {
		newtempl = dir + "\\" + templ;
		CFileFind ff;
		if (!ff.FindFile(m_pDoc->m_shop.m_Catalog + "\\" + newtempl)) {
			// Datei nicht vorhanden
			errOut.Format("Vorlage %d: %s für Seite %d nicht gefunden",
				nTemplateID, newtempl, pPage->GetIntIdNr());
			return -1;
		} else {
			newtempl.Replace('\\', '/');
			if (nTemplateID == 1) {
				if (pPage->pageexroot->GetTemplate() != newtempl) {
					// Datei vorhanden und unterschiedlich zur evtl eingetragenen Datei
					pPage->pageexroot->setTemplate(newtempl);
					m_pDoc->SetModifiedFlag();
				}
			} else if (nTemplateID == 2) {
				if (pPage->pageexroot->GetTemplate2() != newtempl) {
					// Datei vorhanden und unterschiedlich zur evtl eingetragenen Datei
					pPage->pageexroot->setTemplate2(newtempl);
					m_pDoc->SetModifiedFlag();
				}
			} else if (nTemplateID == 3) {
				if (pPage->pageexroot->GetTemplate3() != newtempl) {
					// Datei vorhanden und unterschiedlich zur evtl eingetragenen Datei
					pPage->pageexroot->setTemplate3(newtempl);
					m_pDoc->SetModifiedFlag();
				}
			}
			return 1;
		}
	}

	return 0;
}


void CDlgSubcatTemplatesFromDir::setFromDir(CString dir, int &nOk, int &nErrors, CStringList* pErrors) {
	nOk = 0; nErrors = 0;
	
	POSITION pos = m_pDoc->mypages.GetHeadPosition();
	while (pos) {
		CPage *p = m_pDoc->mypages.GetAt(pos);
		int ret = -1;

		CString errOut;
		
		// Vorlagen 1-3
		for (int i = 1; i <= 3; i++) {
			errOut = "";
			ret = setTemplate(p, dir, i, errOut);
			if (ret == 1) {
				nOk++;
			} else {
				if (ret == -1) {
					nErrors++;
					pErrors->AddTail(errOut);
				}
			}
		}

		m_pDoc->mypages.GetNext(pos);
	}

	UpdateData(TRUE);
	if (xdtemplate() && dir.GetLength() && m_detailtempl) {

		//für alle Artikel
		pos = m_pDoc->myitems.GetHeadPosition();
		while (pos) {
			CItem* it = m_pDoc->myitems.GetAt(pos);
			//Pfad für Detailvorlage in xdtemplate eintragen
			CString templ = it->GetTemplate();
			templ.Replace('/', '\\');
			
			// Name des Unterverzeichnisses entfernen
			// Weitere Unterverzeichnisse darunter bleiben jedoch erhalten
			int index = templ.Find('\\');
			if (index > -1) {
				templ.Delete(0, index+1);
			}
		
			// Gültige 1. Vorlage?
			if (templ.GetLength() > 2) {
				templ = dir + "/" + templ;
			}
			POSITION pos2 = it->itemexroot->extra_attrib_data.GetHeadPosition();
			while (pos2) {
				CCatAttribData* cat = it->itemexroot->extra_attrib_data.GetAt(pos2);
				if (cat->name == "xdtemplate") {
					cat->SetValue(templ, it);
					break;
				}
				it->itemexroot->extra_attrib_data.GetNext(pos2);
			}
			m_pDoc->myitems.GetNext(pos);
		}
	}
}

bool CDlgSubcatTemplatesFromDir::xdtemplate() {
	// existiert xdtemplate
	bool found = false;
	POSITION pos = CItemEx::extra_attrib_name.GetHeadPosition();
	while (pos) {
		CCatAttribName* pname = CItemEx::extra_attrib_name.GetAt(pos);
		if (pname->name == "xdtemplate") {
			found=true;
			break;
		}
		CItemEx::extra_attrib_name.GetNext(pos);
	}
	return found;
}


void CDlgSubcatTemplatesFromDir::OnBnClickedBtnSetTemplates()
{
	
}


#include "dbstatusdlg.h"
void CDlgSubcatTemplatesFromDir::OnBnClickedOk()
{
	CString dir = "";
	GetDlgItem(IDC_EDIT_DIR)->GetWindowText(dir);

	if (dir != "") {
		CStringList errors;
		int ok = 0, err = 0;

		CDBStatusDlg* dlg = new CDBStatusDlg(NULL, "Eintragen der Vorlagen", TRUE);
		// Verhindert Absturz durch den möglichen Fokus im VPEEdit 
		dlg->SetActiveWindow();
		dlg->m_CancelButton.ShowWindow(SW_HIDE);
		dlg->m_WeiterButton.SetWindowText("OK");
		dlg->m_WeiterButton.EnableWindow(0);
		dlg->m_ClearButton.ShowWindow(SW_HIDE);
		dlg->m_WiederhButton.ShowWindow(SW_HIDE);

		dlg->Display("Beginne mit dem Eintragen der Vorlagen ...\r\n");    
		
		setFromDir(dir, ok, err, &errors);

		CString msg = ""; 
		
		POSITION pos = errors.GetHeadPosition();
		while (pos) {
			CString line = errors.GetAt(pos);
			msg += line + "\r\n";
			errors.GetNext(pos);
		}
		
		dlg->Display(msg, FALSE, FALSE, FALSE, RGB(255,0,0));

		msg.Format("Eintragen der Vorlagen abgeschlossen (%d ok, %d nicht gefunden)\r\n", ok, err);

		dlg->Display(msg, TRUE, TRUE);

		dlg->m_WeiterButton.EnableWindow(1);
	} else {
		AfxMessageBox("Sie haben kein Verzeichnis ausgewählt.");
		return;
	}
	OnOK();
}
