// IstoolMidFrame.h:
//

#if !defined(AFX_ISTOOMIDFRAME_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_)
#define AFX_ISTOOLMIDFRAME_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CIstoolMidFrame

class CIstoolMView;
class CIstoolAuftrListView;
class CIstoolKundenSView;
class CIstooKIPListView;
class CIstoolKundenSView;



class CIstoolMidFrame : public CFrameWnd {
protected:
	DECLARE_DYNCREATE(CIstoolMidFrame)
	~CIstoolMidFrame();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIstoolMidFrame)
	public:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo); 
	//}}AFX_VIRTUAL
	DECLARE_MESSAGE_MAP()

	public:
	CIstoolMView *m_pMView;
	CIstoolAuftrListView *m_pAuftrListView;
	CIstoolKundenSView *m_pKundenSView;
 
	int m_nCurrentViewID;
	void SwitchToView(UINT nView);
};


#endif // AFX_ISTOOLMIDFRAME_H__2E3EDC25_C66B_44A4_B551_04CD80E8DBA6__INCLUDED_
