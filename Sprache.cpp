// Sprache.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "IstoolDoc.h"
#include "SpracheNeu.h"
#include "util.h"
#include "Sprache.h"
#include "pilotini.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSprache 


CSprache::CSprache(CIstoolDoc *doc, CWnd* pParent /*=NULL*/)
	: CDialog(CSprache::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSprache)
		// HINWEIS: Der Klassen-Assistent fügt hier Elementinitialisierung ein
	//}}AFX_DATA_INIT
	mydoc = doc;

	// vorhandene Sprachen laden
	for (int i=0; i <= MAXLANG; ++i) {
	   CString laname, fname;
	   laname.Format("lang%d",i+1);
	   fname.Format("file%d",i+1);
	   lname[i] = Cpilotini::GetProjectProfileString("language",laname);
	   lfile[i] = Cpilotini::GetProjectProfileString("language",fname);
	}  
	// eingestellte Sprache suchen
	for (int i=0; i <= MAXLANG; ++i) {
		if (lname[i] == mydoc->m_shop.lang_name) {
				act_lang = i;
		}
	}
}


void CSprache::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSprache)
	DDX_Control(pDX, IDC_SPRACHE, m_sprache);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSprache, CDialog)
	//{{AFX_MSG_MAP(CSprache)
	ON_BN_CLICKED(IDC_SPRACHE_NEU, OnSpracheNeu)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CSprache 

void CSprache::OnSpracheNeu() 
{
	CSpracheNeu dlg;
	dlg.m_VorlagenVerz = ((CIstoolApp*)AfxGetApp())->m_ProgDir;
	dlg.DoModal();

}

BOOL CSprache::OnInitDialog() 
{
	CString name;
	CDialog::OnInitDialog();
	m_sprache.DeleteString(0);
	int index;

	for (int i=MAXLANG; i >= 0; --i) {
		if ( (lname[i].GetLength() > 0) && (lfile[i].GetLength() > 0) ) {
			index = m_sprache.InsertString(0,lname[i]);
		 	m_sprache.SetItemDataPtr(index,&lfile[i]);
		}
	}

	m_sprache.SetCurSel(act_lang);

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX-Eigenschaftenseiten sollten FALSE zurückgeben
}

BOOL CSprache::ReadLanguageUser(CString strIslFile, CMapStringToString &out) {
	out.RemoveAll();
	//TRACE("# CSprache::ReadLanguageUser(%s)\n", mydoc->m_shop.m_Catalog + "\\" + strIslFile);

	try {
		CStringArray keys, vals;
		BOOL res = ReadLanguage(mydoc->m_shop.m_Catalog + "\\" + strIslFile, keys, vals);

		for (int i = 0; i < keys.GetCount(); i++) {
			out.SetAt(keys[i], vals[i]);
		}

		return res;
	} catch (CFileException* ex) {
		throw ex;
	}

	return FALSE;
}

BOOL CSprache::ReadLanguageDefault(CString strIslFile, CStringArray& outKeys, CStringArray& outVals) {
	//TRACE("# CSprache::ReadLanguageDefault(%s)\n", ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\" + strIslFile);

	try {
		return ReadLanguage(((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\" + strIslFile, outKeys, outVals);
	} catch (CFileException* ex) {
		// Für Default-Datei keine Fehlermeldung weiterreichen und ausgeben.
		ex->Delete();
		return FALSE;
	}

	return FALSE;
}

BOOL CSprache::ReadLanguage(CString strIslFile, CStringArray& outKeys, CStringArray& outVals) {
	CStdioFile f;
	outKeys.RemoveAll();
	outVals.RemoveAll();

	//TRACE("# CSprache::ReadLanguage(%s)\n", strIslFile);
	
	try {
		
		if (!f.Open(strIslFile, CFile::modeRead)) {
			//TRACE("# --- file not found, aborting ---\n\n");
			return FALSE;
		}

		CString ln = "";
		while (f.ReadString(ln)) {
			//Kommentar ist ;
			if ((ln.Find('=') >= 0) && (ln[0] != ';')) {
				int k = 0;
				CString id = CUtil::GetToken(ln,'=',k);
				CString text= ln.Right(ln.GetLength() - k);
				CString dummy = "";
				
				//TRACE("### read id(%s): %s\n", id, text);
				
				//out.SetAt(id, text);
				outKeys.Add(id);
				outVals.Add(text);
			}
		}

		//TRACE("# done\n\n");

		f.Close();
		return TRUE;

	} catch (CFileException* ex) {
		throw ex;
	}
	return FALSE;
}

/*
void CSprache::ReadLanguageFile(CString actname)
{
	CTextObj *t;
	CStringList newTexts;

	// alle Einträge löschen
	if (!mydoc->texts.IsEmpty()) {
		POSITION i = mydoc->texts.GetHeadPosition();
		while (i) {
			t = mydoc->texts.GetAt(i);
			delete t;
			mydoc->texts.GetNext(i);
		}
		mydoc->texts.RemoveAll();
	}
	act_lang = -1;
	for (int i=0; i <= MAXLANG; ++i) {
		if (lname[i].GetLength()) {
			if ((lname[i] == actname)) {
					act_lang = i;
			}
			
			try // Alle vorhandenen Sprachdateien einlesen
			{
				CStringArray defKeys, defVals;
				CMapStringToString language;
				CString strCurFile = lfile[i];

				BOOL bDefaults = ReadLanguageDefault(strCurFile, defKeys, defVals);
				BOOL bLanguage = ReadLanguageUser(strCurFile, language);

				if (!bLanguage) {
					// Keine Datei im Projektverzeichnis gefunden
					// Dann hatte der Benutzer bisher die Sprachen im Prog-Verzeichnis bearbeitet,
					// oder aber er hatte noch nie eine Anpassung vorgenommen...
					if (!CopyFile( // Durch Installer einmal angelegte Sicherheitskopie verwenden
							((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\" + strCurFile + ".bak",
							mydoc->m_shop.m_Catalog + "\\" + strCurFile, 
							FALSE
						)
					) {
						// Die Sicherungskopie gibt es nicht, also hatte der Benutzer die 
						// Dateien nicht verändert, sodass der Uninstaller die Dateien wieder gelöscht hatte.
						// In diesem Fall die neue Referenzdatei verwenden.
						CopyFile(
							((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\" + strCurFile,
							mydoc->m_shop.m_Catalog + "\\" + strCurFile, 
							FALSE
						);
					}

					// Neu einlesen
					bLanguage = ReadLanguageUser(strCurFile, language);
				}
				
				{
					CStringArray newLines;
					// Datei im Projektverz. vorhanden.
					// Sind in der Referenzdatei neue Texte hinzugekommen?
					for (int i = 0; i < defKeys.GetCount(); i++) {
						CString dummy = "";
						if (!language.Lookup(defKeys[i], dummy)) {
							// Neuer Text! direkt verwenden
							language.SetAt(defKeys[i], defVals[i]);
							if (!newTexts.Find(defKeys[i])) newTexts.AddTail(defKeys[i]);
							newLines.Add(defKeys[i] + "=" + defVals[i] + "\n");
						}
					}

					// Neue Texte in alte Datei eintragen
					if (newLines.GetCount()) {
						CStdioFile f;
						if (f.Open(mydoc->m_shop.m_Catalog + "\\" + strCurFile, CFile::modeWrite)) {
							f.SeekToEnd();
							f.WriteString("\n\n; Hinzugefügt durch ShopPilot EP " + CString(VERSION) + "\n");
							for (int i = 0; i < newLines.GetCount(); i++) {
								f.WriteString(newLines[i]);
							}
							f.Close();
						}
					}
				}
				
				if (bLanguage) {
					POSITION pos = language.GetStartPosition();
					while (pos) {
						CString key = "";
						CString val = "";
						language.GetNextAssoc(pos, key, val);

						int k = 0;
						t = new CTextObj;
						t->lang = i;
						t->ident = key;
						t->text = val;
						mydoc->texts.AddTail(t);
					}
				}
			}
			catch( CFileException* e )
			{
				CString msg = "";
				msg.Format("Die %d. Sprachdatei '%s' konnte nicht geöffnet werden.\nc=%d ose=%u", i, e->m_strFileName, e->m_cause, e->m_lOsError);
				AfxMessageBox(msg);
				//e->ReportError();
				e->Delete();
			}
		}
	}
	// default Sprache nehmen
	if (act_lang == -1) act_lang=0;

	if (newTexts.GetCount()) {
		// Hinweise ausgeben
		CString msg = "Die folgenden neuen Texte wurden zu Ihren Sprachdateien hinzugefügt\nund mit Vorgabetexten vorbelegt:\n\n";
		POSITION pos = newTexts.GetHeadPosition();
		while (pos) {
			CString key = newTexts.GetAt(pos);
			msg += "\t-" + key + "\n"; 
			newTexts.GetNext(pos);
		}
		msg += "\nBitte überprüfen Sie alle Sprachdateien in Ihren Projektverzeichnissen\nund passen Sie die Vorgabetexte dort bei Bedarf an.";
		AfxMessageBox(msg);
	}
}
*/


void CSprache::OnOK() 
{
	int i;
	i =m_sprache.GetCurSel();
	//ReadLanguageFile(lname[i]);
	mydoc->m_shop.lang_name = lname[i];
	CDialog::OnOK();
}
