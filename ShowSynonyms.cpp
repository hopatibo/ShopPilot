// ShowSynonyms.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "istooldoc.h"
#include "StatObj.h"
#include "ShowSynonyms.h"
#include ".\showsynonyms.h"
#include "Synonym.h"
#include "addsynonym.h"
#include "Util.h"
#include "PreviewFileDlg.h"

// CShowSynonyms-Dialogfeld

IMPLEMENT_DYNAMIC(CShowSynonyms, CDialog)
CShowSynonyms::CShowSynonyms(CShop *pShop, CWnd* pParent /*=NULL*/)
	: CDialog(CShowSynonyms::IDD, pParent)
{
	m_pShop = pShop;
}

CShowSynonyms::~CShowSynonyms()
{
}

void CShowSynonyms::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SynList, m_synListCtrl);
}


BEGIN_MESSAGE_MAP(CShowSynonyms, CDialog)
	ON_BN_CLICKED(IDC_SYNDEL, OnBnClickedSyndel)
	//ON_BN_CLICKED(IDC_SYNEDIT, OnBnClickedSynedit)
	ON_BN_CLICKED(IDC_SYNDELALL, OnBnClickedSyndelall)
	ON_BN_CLICKED(IDC_ADDSYN, OnBnClickedAddsyn)
	ON_BN_CLICKED(IDC_IMPSYN, OnBnClickedImport)
END_MESSAGE_MAP()


// CShowSynonyms-Meldungshandler

BOOL CShowSynonyms::OnInitDialog()
{
	CDialog::OnInitDialog();

	//Löschbuttons ein bzw. aktivieren bzw. deaktivieren
	if (m_pShop->m_SynonymList.GetCount() == 0)
	{
		GetDlgItem(IDC_SYNDELALL)->EnableWindow(0);
		GetDlgItem(IDC_SYNDEL)->EnableWindow(0);
	}
	else
	{
		GetDlgItem(IDC_SYNDELALL)->EnableWindow(1);
		GetDlgItem(IDC_SYNDEL)->EnableWindow(1);
	}

	m_synListCtrl.DeleteColumn(0);
	m_synListCtrl.DeleteColumn(0);
	m_synListCtrl.ModifyStyle(0,LVS_REPORT);
	m_synListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	m_synListCtrl.InsertColumn(0,"Suchwort",LVCFMT_LEFT,200);
	m_synListCtrl.InsertColumn(1,"Synonym",LVCFMT_LEFT,200);

	//Einfügen der Items
	int lauf = 0;
	POSITION pos = m_pShop->m_SynonymList.GetHeadPosition();

	while(pos)
	{
		CSynonym* syn = (CSynonym*)m_pShop->m_SynonymList.GetAt(pos);
		CString key = syn->GetSynKey();
		CString synonym = syn->GetSynonym();
		m_synListCtrl.InsertItem(lauf, key);
		m_synListCtrl.SetItemText(lauf, 1, synonym);
		
		lauf++;
		m_pShop->m_SynonymList.GetNext(pos);
	}
	

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

void CShowSynonyms::OnBnClickedSyndel()
{
	int sel = m_synListCtrl.GetSelectionMark();
	if (sel == -1)
	{
		AfxMessageBox("Bitte wählen Sie zuerst ein Synonym aus");
		return;
	}


	CString key =  m_synListCtrl.GetItemText(sel,0);
	POSITION pos = m_pShop->m_SynonymList.GetHeadPosition();
	
	int ok = AfxMessageBox("Synonym zu '" + key + "' wirklich löschen?", MB_YESNO);

	if (ok == IDYES){

		while(pos)
		{
			CSynonym* syn = (CSynonym*)m_pShop->m_SynonymList.GetAt(pos);
			if (syn->GetSynKey() == key)
			{
				m_pShop->m_SynonymList.RemoveAt(pos);
				delete syn;
				m_synListCtrl.DeleteItem(sel);
				m_synListCtrl.SetSelectionMark(-1);
				CStatObj* obj = ((CIstoolApp*) AfxGetApp())->GetDocument()->mystats.GetHead();
				POSITION pos2 = obj->mysearch.GetHeadPosition();
				while (pos2)
				{
					CStatSearch* se = obj->mysearch.GetAt(pos2);
					CString word = se->searchword;
					if (word.MakeLower().Trim(" ") == key.MakeLower().Trim(" "))
					{
						se->status = "";
					}
					obj->mysearch.GetNext(pos2);
				}
				((CIstoolApp*) AfxGetApp())->GetDocument()->SetModifiedFlag();
				break;
			}
			m_pShop->m_SynonymList.GetNext(pos);
		}

		if (m_synListCtrl.GetItemCount() == 0)
		{
			GetDlgItem(IDC_SYNDELALL)->EnableWindow(0);
			GetDlgItem(IDC_SYNDEL)->EnableWindow(0);
		}
	}
}

//void CShowSynonyms::OnBnClickedSynedit()
//{
	// TODO: Fügen Sie hier Ihren Kontrollbehandlungscode für die Benachrichtigung ein.
//}

void CShowSynonyms::OnBnClickedSyndelall()
{
	int sel = AfxMessageBox("Sind Sie sicher, dass Sie die gesamte Liste löschen wollen?", MB_YESNO);

	if (sel == IDYES)
	{
		GetDlgItem(IDC_SYNDELALL)->EnableWindow(0);
		GetDlgItem(IDC_SYNDEL)->EnableWindow(0);
		int anz = m_synListCtrl.GetItemCount();
		
		for(int i=0; i<=anz;i++)
		{
			CString key =  m_synListCtrl.GetItemText(0,0);
			//Synonym aus ObjList entfernen
			POSITION pos = m_pShop->m_SynonymList.GetHeadPosition();
			while(pos)
			{
				CSynonym* syn = (CSynonym*)m_pShop->m_SynonymList.GetAt(pos);
				if (syn->GetSynKey() == key)
				{
					m_pShop->m_SynonymList.RemoveAt(pos);
					delete syn;
					m_synListCtrl.DeleteItem(0);
					CStatObj* obj = ((CIstoolApp*) AfxGetApp())->GetDocument()->mystats.GetHead();
					POSITION pos2 = obj->mysearch.GetHeadPosition();
					while (pos2)
					{
						CStatSearch* se = obj->mysearch.GetAt(pos2);
						CString word = se->searchword;
						if (word.MakeLower().Trim(" ") == key.MakeLower().Trim(" "))
						{
							se->status = "";
						}
						obj->mysearch.GetNext(pos2);
					}
					break;
				}
				m_pShop->m_SynonymList.GetNext(pos);
			}

		}
		((CIstoolApp*) AfxGetApp())->GetDocument()->SetModifiedFlag();

	}
}

void CShowSynonyms::OnBnClickedAddsyn()
{
	bool found = false;
	CAddSynonym addsyn("", 0);
	
	if (addsyn.DoModal() == IDOK)
	{
		CString synonym = addsyn.m_synonym;
		CString synkey = addsyn.m_synKey;

//		synonym.MakeLower();
		synkey.MakeLower();
		synkey.Trim(" ");
		synonym.Trim(" ");

		CSynonym* syn = new CSynonym;
		syn->SetSynKey(synkey);
		syn->SetSynonym(synonym);
		m_pShop->m_SynonymList.AddTail(syn);
		m_synListCtrl.DeleteAllItems();
		this->OnInitDialog();
		((CIstoolApp*) AfxGetApp())->GetDocument()->SetModifiedFlag();

		//Falls in Suche Status updaten

		CStatObj *stat = (((CIstoolApp*) AfxGetApp())->GetDocument()->mystats).GetHead();
		POSITION pos = stat->mysearch.GetHeadPosition();

		while (pos)
		{
			CStatSearch* ss = stat->mysearch.GetAt(pos);
			CString word = ss->searchword;
			if ((word.Trim(" ").MakeLower()) == synkey)
			{
				ss->status = "Ja";
			}
			stat->mysearch.GetNext(pos);
		}
	}
	if (m_synListCtrl.GetItemCount() > 0)
	{
		GetDlgItem(IDC_SYNDELALL)->EnableWindow(1);
		GetDlgItem(IDC_SYNDEL)->EnableWindow(1);
	}

}

void CShowSynonyms::OnBnClickedImport()
{
	// Dateiauswahl
	CPreviewFileDlg dlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
		"CSV-Dateien (*.csv)|*.csv|Alle Dateien (*.*)|*.*||",
		IDD_FILEOPENPREVIEW_SYNIMPORT, this);

	if (dlg.DoModal() == IDOK)
	{
		CStdioFile f;
		if ( f.Open(dlg.GetPathName(), CStdioFile::modeRead) )
		{
			int rowNo = 0;
			bool fail = false;

			CString line;
			CStringArray columns;
			CObList synonyms;

			while ( f.ReadString(line) )
			{
				// Zeile für Zeile parsen
				rowNo++;

				if (ParseLine(line, columns))
				{
					if (columns.GetCount() != 2)
					{
						fail = true;
						break;
					}

					// Synonym erzeugen und in die Liste einfügen
					CSynonym *syn = new CSynonym();
					CString synonym;
					CString synkey;
					synkey  = columns.GetAt(0);
					synonym = columns.GetAt(1);
					synkey.MakeLower();
					synkey.Trim(" ");
					synonym.Trim(" ");
					syn->SetSynKey(synkey);
					syn->SetSynonym(synonym);
					syn->SetModified();
					synonyms.AddTail(syn);

					columns.RemoveAll();
				}
				else
				{
					fail = true;
					break;
				}
			}

			if (fail)
			{
				// gesammelte Synonyme freigeben
				while (synonyms.GetCount()) {
					delete synonyms.RemoveHead();
				}

				CString msg;
				msg.Format("Die CSV-Datei konnte nicht gelesen werden.\n"
					"Die %d. Zeile weist ein falsches Format auf.",	rowNo);

				MessageBox(msg, "Fehler", MB_ICONERROR);
			}
			else
			{
				// gesammelte Synonyme in die Liste übernehmen
				m_pShop->m_SynonymList.AddTail(&synonyms);

				// Ansicht aktualisieren
				m_synListCtrl.DeleteAllItems();
				this->OnInitDialog();

				((CIstoolApp*) AfxGetApp())->GetDocument()->SetModifiedFlag(); // geändert
			}

			f.Close();
		}
		else
		{
			MessageBox("Die Datei konnte nicht geöffnet werden", "Fehler", MB_ICONERROR);
		}
	}
}

bool CShowSynonyms::ParseLine(CString line, CStringArray &columns)
{
	bool inQuotes = false;	// in Anführungszeichen?
	CString curColumn = "";	// aktueller Spalten (Zellen) -wert
	CString ch;				// zuletzt betrachtetes Zeichen

	for (int i = 0; i < line.GetLength(); i++)
	{
		ch = line.GetAt(i);	// Zeichen betrachten

		if (inQuotes)
		{
			if (ch == "\"")
			{
				inQuotes = false;	// ab jetzt nicht mehr in Anführungszeichen
			}
			else
			{
				curColumn.Append(ch);
			}
		}
		else
		{
			if (ch == "\"")
			{
				inQuotes = true;	// ab jetzt in Anführungszeichen
			}
			else if (ch == ";")
			{
				columns.Add(curColumn);	// Wert anhängen
				curColumn = "";
			}
			else
			{
				curColumn.Append(ch);
			}
		}
	}

	if (inQuotes)
	{
		return false;	// darf nicht sein
	}

	columns.Add(curColumn);	// ausstehende Spalte hinzufügen

	return true;
}