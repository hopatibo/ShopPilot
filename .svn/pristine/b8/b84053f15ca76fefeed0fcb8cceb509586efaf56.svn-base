#ifndef AFX_INSERTFILEDLG_H__BF202662_3540_11D2_AF41_444553540000__INCLUDED_
#define AFX_INSERTFILEDLG_H__BF202662_3540_11D2_AF41_444553540000__INCLUDED_
#include "afxcmn.h"

// InsertFileDlg.h : Header-Datei
//
 
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CInsertFileDlg 
#include "resize.h"
#include "flatlistctrl.h"

class CIstoolDoc;

class CInsertFileDlg : public CResizeDialog
{
// Konstruktion
public:
	CInsertFileDlg(CIstoolDoc *doc, CWnd* pParent = NULL);   // Standardkonstruktor
	CStringList m_files;

// Dialogfelddaten
	//{{AFX_DATA(CInsertFileDlg)
	enum { IDD = IDD_INSERT };
	//CListBox	m_dateiliste;
	//}}AFX_DATA
	CIstoolDoc * pdoc; 
	//int index;
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CInsertFileDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL


// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CInsertFileDlg)
	afx_msg void OnDateiAusw();
	afx_msg void OnDateiLoeschen();
	afx_msg void OnDateiEdit();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	virtual void SavePlacement(CWnd* pWndSaveFor); // save window placement to registry
	virtual void LoadPlacement(CWnd* pWndRestoreFor); // load saved window placement from registry
public:
	CFlatListCtrl m_listctrl;
	CString GetFileExtension(CString filename);
	afx_msg void OnNMDblclkListFiles(NMHDR *pNMHDR, LRESULT *pResult);
	int GetCurSelItem(void);
	void UpdateBtnStates(void);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnNMClickListFiles(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
	BOOL PreTranslateMessage( MSG* pMsg);
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_INSERTFILEDLG_H__BF202662_3540_11D2_AF41_444553540000__INCLUDED_
