#ifndef AFX_OD_TABATTRIB_ART_H__9F138002_105B_11D3_BE5F_CD750B158E51__INCLUDED_
#define AFX_OD_TABATTRIB_ART_H__9F138002_105B_11D3_BE5F_CD750B158E51__INCLUDED_

// od_tabattrib_art.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld od_tabattrib_art 


class od_selected_attrib;

class od_tabattrib_art : public CDialog
{
// Konstruktion
public:
	void EditAttrib(int iNr);
	void putit(CString  s);
	od_tabattrib_art(CStringList* col, od_selected_attrib *attrib, int max, CWnd* pParent = NULL);   // standard constructor
	int maxattrib; //Anzahl der Attribute - 1
// Dialogfelddaten
	//{{AFX_DATA(od_tabattrib_art)
	enum { IDD = IDD_OD_TABATTRIB_ART };
	// HINWEIS: Der Klassen-Assistent fügt hier Datenelemente ein
	CListBox	m_alist;
	//}}AFX_DATA
	CString Caption;
	CStringList *mycol;
	od_selected_attrib *myattrib;
	CBitmap  zuord,loesch,edit;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(od_tabattrib_art)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(od_tabattrib_art)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	afx_msg void OnPutatrib1();
	afx_msg void OnPutatrib2();
	afx_msg void OnPutatrib3();
	afx_msg void OnPutatrib4();
	afx_msg void OnPutatrib5(); 
	afx_msg void OnPutatrib6();
	afx_msg void OnPutatrib7();
	afx_msg void OnPutatrib8();
	afx_msg void OnPutatrib9();
	afx_msg void OnPutatrib10();
	afx_msg void OnPutatrib11();
	afx_msg void OnPutatrib12();
	afx_msg void OnPutatrib13();
	afx_msg void OnPutatrib14();
	afx_msg void OnPutatrib15();
	afx_msg void OnPutatrib16();
	afx_msg void OnPutatrib17();
	afx_msg void OnPutatrib18();
	afx_msg void OnPutatrib19();
	afx_msg void OnPutatrib20();
	afx_msg void OnPutatrib21();
	afx_msg void OnPutatrib22();
	afx_msg void OnPutatrib23();
	afx_msg void OnPutatrib24();
	afx_msg void OnPutatrib25();


	afx_msg void OnDelattrib1();
	afx_msg void OnDelattrib2();
	afx_msg void OnDelattrib3();
	afx_msg void OnDelattrib4();
	afx_msg void OnDelattrib5(); 
	afx_msg void OnDelattrib6();
	afx_msg void OnDelattrib7();
	afx_msg void OnDelattrib8();
	afx_msg void OnDelattrib9();
	afx_msg void OnDelattrib10();
	afx_msg void OnDelattrib11();
	afx_msg void OnDelattrib12();
	afx_msg void OnDelattrib13();
	afx_msg void OnDelattrib14();
	afx_msg void OnDelattrib15();
	afx_msg void OnDelattrib16();
	afx_msg void OnDelattrib17();
	afx_msg void OnDelattrib18();
	afx_msg void OnDelattrib19();
	afx_msg void OnDelattrib20();
	afx_msg void OnDelattrib21();
	afx_msg void OnDelattrib22();
	afx_msg void OnDelattrib23();
	afx_msg void OnDelattrib24();
	afx_msg void OnDelattrib25();



	afx_msg void OnEditattrib1();
	afx_msg void OnEditattrib2();
	afx_msg void OnEditattrib3();
	afx_msg void OnEditattrib4();
	afx_msg void OnEditattrib5();
	afx_msg void OnEditattrib6();
	afx_msg void OnEditattrib7();
	afx_msg void OnEditattrib8();
	afx_msg void OnEditattrib9();
	afx_msg void OnEditattrib10();
	afx_msg void OnEditattrib11();
	afx_msg void OnEditattrib12();
	afx_msg void OnEditattrib13();
	afx_msg void OnEditattrib14();
	afx_msg void OnEditattrib15();
	afx_msg void OnEditattrib16();
	afx_msg void OnEditattrib17();
	afx_msg void OnEditattrib18();
	afx_msg void OnEditattrib19();
	afx_msg void OnEditattrib20();
	afx_msg void OnEditattrib21();
	afx_msg void OnEditattrib22();
	afx_msg void OnEditattrib23();
	afx_msg void OnEditattrib24();
	afx_msg void OnEditattrib25();
	

	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_OD_TABATTRIB_ART_H__9F138002_105B_11D3_BE5F_CD750B158E51__INCLUDED_
