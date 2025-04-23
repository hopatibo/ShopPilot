#ifndef AFX_OrderHaendlerPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_OrderHaendlerPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_

// OrderHaendlerPg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderHaendlerPg 
class CIstoolDoc;
class CHaendlerData;

class COrderHaendlerPg : public CPropertyPage
{
	DECLARE_DYNCREATE(COrderHaendlerPg)

// Konstruktion
public:
	CString m_VorlagenVerz;
	COrderHaendlerPg(CIstoolDoc *p=NULL);
	~COrderHaendlerPg();
	CIstoolDoc *pdoc;
	void UpdateAll();
	CListCtrl *mylist;
	CImageList myImageList;

	void insertHaendler(CHaendlerData* hd, int positon);	
	void updateHaendler(CHaendlerData* hd, int pos);

// Dialogfelddaten
	//{{AFX_DATA(CHaendlerDlg)
	enum { IDD = IDD_HAENDLER };
	CListCtrl	m_haendlerlist;
		// HINWEIS: Der Klassen-Assistent fügt hier Datenelemente ein
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CHaendlerDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CHaendlerDlg)
		virtual BOOL OnInitDialog();
		afx_msg void OnDblclkHaendlerliste(NMHDR* pNMHDR, LRESULT* pResult);
		afx_msg void OnLoeschen();
		afx_msg void OnStandard();
		afx_msg void OnClickHaendlerliste(NMHDR* pNMHDR, LRESULT* pResult);
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_OrderHaendlerPG_H__2884BB42_65E1_11D2_AF41_442B08C10000__INCLUDED_
