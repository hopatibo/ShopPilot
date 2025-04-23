#if !defined(AFX_DBSTATUSDLG_H__D3EEB901_3C9B_11D4_8D7B_004854639876__INCLUDED_)
#define AFX_DBSTATUSDLG_H__D3EEB901_3C9B_11D4_8D7B_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DBStatusDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CDBStatusDlg 

#define IDC_DBSD_INFO     12
#define IDC_DBSD_PROGRESS 25


#define IDC_DBSD_CANCEL   17
#define IDC_DBSD_WEITER   18
#define IDC_DBSD_CLEAR    19
#define IDC_DBSD_WIEDERH  20
#define IDC_DBSD_COPY	  25


class CDBStatusDlg : public CWnd
{
// Construction/Destruction
public:
	CDBStatusDlg();
    CDBStatusDlg(CWnd* pParent, LPCTSTR pszTitle, BOOL bSmooth = FALSE);
    virtual ~CDBStatusDlg();

    BOOL Create(CWnd* pParent, LPCTSTR pszTitle, BOOL bSmooth = FALSE);
    BOOL GoModal(LPCTSTR pszTitle =_T("Progress"), BOOL bSmooth = FALSE);

protected:
    void CommonConstruct();

// Operations
public:
    void SetRange(int nLower, int nUpper, int nStep = 1);
                                                    // Set range and step size
    int OffsetPos(int nPos);                        // Same as CProgressCtrl
    int StepIt();                                   //    "
    int SetStep(int nStep);                         //    "
    int SetPos(int nPos);                           //    "

    void Hide();                                    // Hide window
    void Show();                                    // Show window

	void Display(CString s, BOOL bBold = FALSE, BOOL bUnderline = FALSE, 
		BOOL bItalic = FALSE, COLORREF rgbColor = RGB(0,0,0));

	void SetWindowSize(int nNumTextLines, int nWindowWidth = 390);

    void PeekAndPump(BOOL bCancelOnESCkey = TRUE);  // Message pumping for modal operation   

   	BOOL m_bwiederholen;
	BOOL m_bweiter;
    BOOL m_cancel;

	CButton       m_CancelButton;
    CButton       m_WeiterButton;
    CButton       m_ClearButton;
    CButton       m_WiederhButton;
public:
	CRichEditCtrl* GetInfoCtrl() { return &m_ctrlInfo; }
// Implementation

public: 
	int	 m_nPrintedLines;

protected:
    BOOL m_bModal;
    BOOL m_bPersistantPosition;

    int  m_nPrevPos, m_nPrevPercent;
    int  m_nStep;
    int  m_nMaxValue, m_nMinValue;
    int  m_nNumTextLines;
	

    CStatic       m_Text;
    CProgressCtrl m_wndProgress;
	CRichEditCtrl	  m_ctrlInfo;

    

    CString       m_strTitle,
                  m_strCancelLabel;

	NONCLIENTMETRICS m_ncm;
    CFont         m_font;


// Overrides
    // ClassWizard generated virtual function overrides
    //{{AFX_VIRTUAL(CDBStatusDlg)
	public:
	virtual BOOL DestroyWindow();
	//}}AFX_VIRTUAL

// Generated message map functions
protected:
    //{{AFX_MSG(CDBStatusDlg)
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
    afx_msg void OnCancel();
    afx_msg void OnClear();
    afx_msg void OnWeiter();
    afx_msg void OnWiederholen();
	afx_msg void OnCopy();
    DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnClose();
};

#endif
/////////////////////////////////////////////////////////////////////////////

