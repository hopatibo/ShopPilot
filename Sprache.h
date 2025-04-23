#ifndef AFX_SPRACHE_H__7B212C02_E6E0_11D2_BE5F_B9D2B5DCEE56__INCLUDED_
#define AFX_SPRACHE_H__7B212C02_E6E0_11D2_BE5F_B9D2B5DCEE56__INCLUDED_

// Sprache.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSprache 

class CIstoolDoc;


class CSprache : public CDialog
{
// Konstruktion
public:
	CSprache(CIstoolDoc *doc, CWnd* pParent = NULL);   // Standardkonstruktor
	CIstoolDoc *mydoc;
// Dialogfelddaten
	//{{AFX_DATA(CSprache)
	enum { IDD = IDD_SPRACHE };
	CComboBox	m_sprache;
	//}}AFX_DATA
	CString lname[MAXLANG + 1];
	CString lfile[MAXLANG + 1];
	int act_lang; // aktuelle Sprache	
	void ReadLanguageFile(CString Language);
	BOOL ReadLanguageDefault(CString strIslFile, CStringArray& outKeys, CStringArray& outVals);
	BOOL ReadLanguageUser(CString strIslFile, CMapStringToString &out);
	BOOL ReadLanguage(CString strIslFile, CStringArray& outKeys, CStringArray& outVals);

	// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSprache)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSprache)
	afx_msg void OnSpracheNeu();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_SPRACHE_H__7B212C02_E6E0_11D2_BE5F_B9D2B5DCEE56__INCLUDED_
