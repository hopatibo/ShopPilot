#pragma once

class COrderItem;
class COrderSheet;
class CFlatVListCtrl;

#include "formviewex.h"
// CIstoolRVOrder-Formularansicht

class CIstoolRVOrder : public CFormViewEx
{
	DECLARE_DYNCREATE(CIstoolRVOrder)

protected:
	CToolTipCtrl m_tooltip;
	void AnnehmenSwitch();
	CIstoolRVOrder();           // Dynamische Erstellung verwendet geschützten Konstruktor
	virtual ~CIstoolRVOrder();

private:
	CFlatVListCtrl* m_pfl;
	CFont m_font;
	LOGFONT m_lf;

public:
	COrderItem* m_save;
	CIstoolDoc* GetDocument();

	enum { IDD = IDD_ARTIKEL_OPTIONEN2 };
	CBitmapButton	m_prev;
	CBitmapButton	m_next;

	void SetButtonStatus(int iIndex = -1);
	BOOL m_bInitialPaint;			// Erstmaliges Zeichnen
	void ResizeNow();
	COrderSheet* UpdatePropSheet(COrderItem* order, int index=-1, int action = 0, COrderItem *save=NULL, CFlatVListCtrl* flctrl = NULL);
	void DrawButtons();
	void SetTitle(CString title);
	void SaveSheet();

// Formulardaten
public:
	COrderSheet *m_pSheet;
	CString m_title;

	int m_index; //Zwischenspeicher
	//XXXCUserData *m_save; //Zwischenspeicher
	int m_action; //Zwischenspeicher


#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void OnDraw(CDC* pDC);      // Überschrieben zum Zeichnen dieser Ansicht

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//{{AFX_MSG(CIstoolRVOrder)
		afx_msg int  OnCreate(LPCREATESTRUCT lpCreateStruct);
		afx_msg void OnSize(UINT nType, int cx, int cy);
		afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
		afx_msg void OnAbbrechen();
		afx_msg void OnAnnehmen();
	//}}AFX_MSG
public:
	afx_msg void OnNext();
	afx_msg void OnPrev();
	DECLARE_MESSAGE_MAP()
protected:
	
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void ResetSheet(void);
};


