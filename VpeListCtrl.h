
#if !defined(AFX_VpeLISTCTRL_H__470DF1C6_9672_11D2_9F6C_0000C0A3B9F2__INCLUDED_)
#define AFX_VpeLISTCTRL_H__470DF1C6_9672_11D2_9F6C_0000C0A3B9F2__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

/////////////////////////////////////////////////////////////////////////////
// CVpeEdit window

#define WM_USER_MESSAGE_NOTIFY				WM_USER + 1
#define	Vpe_EDIT_UNIT						3000
#define Vpe_COMBOBOX_UINT					3001
#define Vpe_DATETIME_UINT					3002
#define	Vpe_EDIT_LONG						3003
		

#include <afxdtctl.h>

typedef enum
{
	FPSPROPERTYITEMTYPE_UNKNOW,				// ERROR
	FPSPROPERTYITEMTYPE_TEXT,				// CVpeEditBox
	FPSPROPERTYITEMTYPE_INTEGER,			// CVpeEditBox
	FPSPROPERTYITEMTYPE_LONG,				// CVpeEditBox
	FPSPROPERTYITEMTYPE_FONT,				// Button
	FPSPROPERTYITEMTYPE_COLOR,				// Button
	FPSPROPERTYITEMTYPE_FILE_HTML,			// Button  File
	FPSPROPERTYITEMTYPE_FILE_IMG,			// Button  File
	FPSPROPERTYITEMTYPE_FILE_MEDIA,			// Button  File
	FPSPROPERTYITEMTYPE_COMBOBOX,			// CComboBox
	FPSPROPERTYITEMTYPE_BOOL,				// DoubleClick
	FPSPROPERTYITEMTYPE_DATE,				// CDateTimeCtrl
	FPSPROPERTYITEMTYPE_TEXTLONG,			// CVpeLongEditBox
}	OPERATION_TYPE;

typedef enum
{
	NO_CONTROL,
	SPIN_CONTROL,
	BUTTON_CONTROL,
}	CONTROL_TYPE;

typedef enum
{
	SPIN_BITMP,
	BUTTON_DOWN_BITMAP,
	BUTTON_UP_BITMAP,
}	BITMAP_LOCATION;

/////////////////////////////////////////////////////////////////////////////
// class CVpeLParam

class CVpeLParam  
{
public:
	CVpeLParam()
	{
		m_Operation_Type	= FPSPROPERTYITEMTYPE_UNKNOW;
		m_Control_Type		= NO_CONTROL;
		m_VpeData			= NULL;
		m_param				= NULL;
	}
	virtual ~CVpeLParam()
	{
	}
	void	SetInfo(OPERATION_TYPE	Operation_Type,
					CONTROL_TYPE Control_Type, 
					void* VpeData = NULL)
			{
				m_Operation_Type	= Operation_Type;
				m_Control_Type		= Control_Type;
				m_VpeData			= VpeData;
			}
	CONTROL_TYPE	GetControlType()
			{return m_Control_Type;}
	OPERATION_TYPE	GetOPType()
			{return m_Operation_Type;}
	void	SetData(void* Vpedata)
			{m_VpeData	= Vpedata;}
	void*	GetData()
			{return m_VpeData;}
// Ursprünglicher Listbox Parameter
	void	SetParam(void* param)
			{m_param	= param;}
	void*	GetParam()
			{return m_param;}
protected:
	void*			m_VpeData;
	void*			m_param;
	OPERATION_TYPE	m_Operation_Type;
	CONTROL_TYPE	m_Control_Type;
};

/////////////////////////////////////////////////////////////////////////////
// CVpeEdit window
class CVpeEdit : public CEdit
{
// Construction
public:
	CVpeEdit();
	virtual ~CVpeEdit();
	BOOL Create(CWnd* pParentWnd, CRect rect, int Index);
	
// Attributes
public:
	BOOL	m_bESC;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVpeEdit)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL
protected:
	int		m_Index	;
	// Generated message map functions
protected:
	//{{AFX_MSG(CVpeEdit)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CVpeComboBox window

class CVpeComboBox : public CComboBox
{
// Construction
public:
	CVpeComboBox();
	virtual ~CVpeComboBox();
	BOOL Create(CWnd* pParentWnd, CRect rect, int Index);
	
// Attributes
public:
	BOOL	m_bESC;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVpeComboBox)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

protected:
	int		m_Index	;
	// Generated message map functions
protected:
	//{{AFX_MSG(CVpeComboBox)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};







/////////////////////////////////////////////////////////////////////////////
// CVpeDateTimeCtrl window

class CVpeDateTimeCtrl : public CDateTimeCtrl
{
// Construction
public:
	CVpeDateTimeCtrl();
	virtual ~CVpeDateTimeCtrl();
	BOOL Create(CWnd* pParentWnd, CRect rect, int Index);
	
// Attributes
public:
	BOOL m_bESC;
	BOOL m_bCLEAR;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVpeDateTimeCtrl)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

protected:
	int	m_Index	;
	// Generated message map functions
protected:
	//{{AFX_MSG(CVpeDateTimeCtrl)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:
	
protected:
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};


/////////////////////////////////////////////////////////////////////////////
// CVpeLongEditCtrl window

class CVpeLongEditCtrl : public CEdit
{
// Construction
public:
	CVpeLongEditCtrl();
	virtual ~CVpeLongEditCtrl();
	BOOL Create(CWnd* pParentWnd, CRect rect, int Index);
	
// Attributes
public:
	BOOL m_bESC;
	BOOL m_bCLEAR;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVpeDateTimeCtrl)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

protected:
	int	m_Index	;
	// Generated message map functions
protected:
	//{{AFX_MSG(CVpeDateTimeCtrl)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};



/////////////////////////////////////////////////////////////////////////////
// CVpeListCtrl window

class CVpeListCtrl : public CListCtrl
{
// Construction
public:
	CVpeListCtrl();
	virtual ~CVpeListCtrl();

// Attributes
public:
	CString m_VorlagenVerz;

// Operations
public:
	void	Initial(CString Title,	int	TitleWidth,
					CString Data,	int	DataWidth);
	BOOL	AddItem(CString			Information, 
					CString			Data, 
					OPERATION_TYPE	Operation_type,
					void*			InputStringList = NULL,
					void*			pram = NULL);
	BOOL	AddItem(CString			Information, 
					int				Data, 
					OPERATION_TYPE	Operation_type,
					void*			InputStringList = NULL,
					void*			pram = NULL);
	BOOL	AddItem(CString			Information, 
					long			Data, 
					OPERATION_TYPE	Operation_type,
					void*			InputStringList = NULL,
					void*			pram = NULL);
	BOOL	DeleteAllItems();
	BOOL	DeleteItem(int nItem );
	// Find Information From Index of ListCtrl
	BOOL	GetData(int				Index,
					OPERATION_TYPE&	Op_type,
					CString&		Title,
					CString&		Data,
					void*&			DataPointer,
					void*&			param);
	// Find Information From Title of ListCtrl
	// If there are 2 exect titles in ListCtrl, this function always
	// return first  data information.
	BOOL	FindData(CString			Title,
					 int&				Index,
					 OPERATION_TYPE&	Op_type,
					 CString&			Data,
					 void*&				DataPointer,
					 void*&				param);
	// Transfer data from InputStringList to VpeFont
	void	FontPassing(LOGFONT*	InputStringList, 
						LOGFONT*	VpeFont);
	BOOL	GetTitle(int	Index, CString& Title);
	CVpeLParam*	GetVpeLParam(int Index);
	
	// externes Flag
	void SetModifiedFlag(BOOL* pModifiedFlag);
	BOOL* m_pModifiedFlag; 

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVpeListCtrl)
	//}}AFX_VIRTUAL

protected:
	CVpeEdit*		m_VpeEdit;
	CVpeComboBox*	m_VpeComBoBox;
	CVpeDateTimeCtrl* m_VpeDateTimeCtrl;
	CDC				m_Bitmap_DC;
	BOOL			CDC_Created;
	CBitmap*		m_pBitmap;
	CVpeLongEditCtrl* m_VpeLongEditCtrl;

protected:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

// override all default ClistCtrl Function
	CImageList* GetImageList(int nImageList) const{return NULL;}
	CImageList* SetImageList(CImageList* pImageList, int nImageListType){return NULL;}
	BOOL GetItem(LV_ITEM* pItem) const{return TRUE;}
	BOOL SetItem(const LV_ITEM* pItem){return TRUE;}
	BOOL SetItem(int nItem, int nSubItem, UINT nMask, LPCTSTR lpszItem,
		int nImage, UINT nState, UINT nStateMask, LPARAM lParam){return TRUE;}
	UINT GetCallbackMask() const{return 1;}
	BOOL SetCallbackMask(UINT nMask){return TRUE;}
	int GetNextItem(int nItem, int nFlags) const{return TRUE;}
	BOOL SetItemPosition(int nItem, POINT pt){return TRUE;}
	BOOL GetItemPosition(int nItem, LPPOINT lpPoint) const{return TRUE;}
	int GetStringWidth(LPCTSTR lpsz) const{return 1;}
	CEdit* GetEditControl() const{return NULL;}
	BOOL GetColumn(int nCol, LV_COLUMN* pColumn) const{return TRUE;}
	BOOL SetColumn(int nCol, const LV_COLUMN* pColumn){return TRUE;}
	int GetColumnWidth(int nCol) const{return 1;}
	
	BOOL GetViewRect(LPRECT lpRect) const{return TRUE;}
	int GetTopIndex() const{return 1;}
	int GetCountPerPage() const{return 1;}
	BOOL GetOrigin(LPPOINT lpPoint) const{return TRUE;}
	BOOL SetItemState(int nItem, LV_ITEM* pItem){return TRUE;}
	BOOL SetItemState(int nItem, UINT nState, UINT nMask){return TRUE;}
	UINT GetItemState(int nItem, UINT nMask) const{return 1;}
	CString GetItemText(int nItem, int nSubItem) const{return "";}
	int GetItemText(int nItem, int nSubItem, LPTSTR lpszText, int nLen) const{return 1;}
	BOOL SetItemText(int nItem, int nSubItem, LPCTSTR lpszText){return TRUE;}
	void SetItemCount(int nItems);
	BOOL SetItemData(int nItem, DWORD dwData){return TRUE;}
	DWORD GetItemData(int nItem) const;
	UINT GetSelectedCount() const{return 1;}

// Operations
	int InsertItem(const LV_ITEM* pItem){return 1;}
	int InsertItem(int nItem, LPCTSTR lpszItem){return 1;}
	int InsertItem(int nItem, LPCTSTR lpszItem, int nImage){return 1;}
	int FindItem(LV_FINDINFO* pFindInfo, int nStart = -1) const{return 1;}
	int HitTest(LV_HITTESTINFO* pHitTestInfo) const{return 1;}
	int HitTest(CPoint pt, UINT* pFlags = NULL) const{return 1;}
	BOOL EnsureVisible(int nItem, BOOL bPartialOK){return TRUE;}
	BOOL Scroll(CSize size){return TRUE;}
	BOOL RedrawItems(int nFirst, int nLast){return TRUE;}
	BOOL Arrange(UINT nCode){return TRUE;}
	CEdit* EditLabel(int nItem){return NULL;}
	int InsertColumn(int nCol, const LV_COLUMN* pColumn){return 1;}
	int InsertColumn(int nCol, LPCTSTR lpszColumnHeading,
		int nFormat = LVCFMT_LEFT, int nWidth = -1, int nSubItem = -1){return 1;}
	BOOL DeleteColumn(int nCol){return TRUE;}
	CImageList* CreateDragImage(int nItem, LPPOINT lpPoint){return NULL;}
	BOOL Update(int nItem){return TRUE;}
	BOOL SortItems(PFNLVCOMPARE pfnCompare, DWORD dwData){return TRUE;}
	BOOL GetItemRect(int nItem, LPRECT lpRect, UINT nCode) const{return TRUE;}


/*	// Functions do not override
	BOOL SetColumnWidth(int nCol, int cx);
	COLORREF GetTextColor() const;
	BOOL SetTextColor(COLORREF cr);
	COLORREF GetTextBkColor() const;
	BOOL SetTextBkColor(COLORREF cr);
*/
	// Vpe Own Function
	
	CRect	GetCellRect(int nItem, int nColumn);
	void	VpeOutText(CString	VpeString, CDC* pDC, CRect* rect);
	CString	FindText(int Index, CVpeLParam*	VpeLParam);
	void*	SetRelatedInfo( OPERATION_TYPE	Operation_type, 
							void*			InputStringList,
							CString			VpeData,
							void*			param);
	void	DataPassing(CStringList*	InputStringList, 
						CStringList*	VpeStringList);

	void	OperateBOOL(int Index, CVpeLParam*&	VpeLParam);
	void	OperateFont(int	Index, CRect rcItem, CVpeLParam*&		VpeLParam);
	void	OperateColor(int	Index, CRect rcItem, CVpeLParam*&	VpeLParam);
	void	OperateSpinInt(int	Index, BOOL	Incerasing);
	void	OperateSpinLong(int	Index, BOOL	Incerasing);
	void	OperateFile_Html(int	Index, CRect rcItem);
	void	OperateFile_Img(int	Index, CRect rcItem);
	void	OperateFile_Media(int	Index, CRect rcItem);
	void	OperateEditBox (int Index, CRect rcItem, CVpeLParam*	VpeLParam);
	void	OperateComboBox(int Index, CRect rcItem, CVpeLParam*	VpeLParam);
	void    OperateDateTimeCtrl(int	Index, CRect rcItem);
	void	OperateLongEditCtrl(int	Index, CRect rcItem);
	void	operateItemAtPoint(CPoint point);
	void	UpdateEditBox (int	Index);
	void	UpdateComboBox(int	Index);
	void	UpdateDateTimeCtrl(int	Index);
	void	UpdateLongEdit(int Index);
	void	DrawDownButton(CRect&	rcItem);
	// Generated message map functions
protected:
	//{{AFX_MSG(CVpeListCtrl)
	afx_msg void OnDestroy();
	afx_msg LRESULT OnUserMessageNotify(WPARAM nID, LPARAM Index);
	afx_msg void OnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VpeLISTCTRL_H__470DF1C6_9672_11D2_9F6C_0000C0A3B9F2__INCLUDED_)
