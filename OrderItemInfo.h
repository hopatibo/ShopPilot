#ifndef AFX_ORDERITEMINFO_H__AFD6D342_4EE3_11D2_AF41_444553540000__INCLUDED_
#define AFX_ORDERITEMINFO_H__AFD6D342_4EE3_11D2_AF41_444553540000__INCLUDED_

// OrderItemInfo.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderItemInfo 

class COrderItem;
class CIstoolDoc;

typedef struct _printpage {
	CStringList lines;
	int pagenr;
} printpage;


class COrderItemInfo : public CEditView
{
// Konstruktion
public:
	COrderItemInfo();   // Standardkonstruktor
	DECLARE_DYNCREATE(COrderItemInfo)

// Dialogfelddaten	
	//{{AFX_DATA(COrderItemInfo)

	//}}AFX_DATA

	void UpdateFormData(COrderItem *oi);
	CString SearchItemDesc(CString it_string);

	CIstoolDoc* GetDocument();

//Printing
protected:
	CIstoolDoc* m_pDoc;
	CDocument* m_pOldDoc;
	POSITION nPrintPos;
	int m_iVerticalSize; //  Vertical page size - see OnBeginPrinting()
	CStringList m_PrintStrings;
	CStringList m_FormStrings;


	CPtrList printpage_list;
	
	//BOOL endeflag;

// Generated message map functions
protected:
	void FillStringList();

public:
	void SetDocument(CIstoolDoc* pdoc);
	void UpdateEditView();
	void ClearView();
	void WriteText(LPCSTR lpszString);
	void SortStringList(CStringList *list);
	static int  Compare_for_Sorting(const void *a , const void *b);

	void ExFilePrint();
	void ExFilePrintPreview();

	virtual void OnPrint(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo) ;
	virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo) ;
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo) ;
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);

	void PrintPageHeader(CDC *pDC, CPrintInfo* pInfo);

	CString	m_blz;
	CString	m_email;
	CString	m_fax;
	CString	m_firma;
	CString	m_konto;
	CString	m_land;
	CString	m_name;
	CString	m_ort;
	CString	m_plz;
	CString	m_strasse;
	CString	m_telefon;
	CString	m_vorname;
	CString	m_zahlungsweise;
	CString	m_anrede;
	CString	m_info;
	CString	m_bestelldaten;
	CString	m_kundennr;
	CString	m_haendlerid;
	CString	m_subkatalogid ;

	CFont *m_font;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderItemInfo)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~COrderItemInfo();

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderItemInfo)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnUpdateFilePrintPreview(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFilePrint(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_ORDERITEMINFO_H__AFD6D342_4EE3_11D2_AF41_444553540000__INCLUDED_
