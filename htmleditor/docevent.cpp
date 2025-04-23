//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// IDispatch for Document Events

#include "stdafx.h"
#include "crtView.h"
#include <mshtml.h>
#include "DocEvent.h"
#include "../mainFrm.h"
#include <mshtmdid.h>
#include "site.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/*
 * CImpIDispatch::CImpIDispatch
 * CImpIDispatch::~CImpIDispatch
 *
 * Parameters (Constructor):
 *  pSite           PCSite of the site we're in.
 *  pUnkOuter       LPUNKNOWN to which we delegate.
 */

CImpIDispatch::CImpIDispatch( CCEditView* pView, LPUNKNOWN pUnkOuter)
{
    m_cRef = 0;
    m_pView = pView;
    m_pUnkOuter = pUnkOuter;
}

CImpIDispatch::~CImpIDispatch( void )
{
	ASSERT( m_cRef == 0 );
}


/*
 * CImpIDispatch::QueryInterface
 * CImpIDispatch::AddRef
 * CImpIDispatch::Release
 *
 * Purpose:
 *  IUnknown members for CImpIDispatch object.
 */

STDMETHODIMP CImpIDispatch::QueryInterface( REFIID riid, void **ppv )
{
    *ppv = NULL;


    if ( IID_IDispatch == riid || DIID_HTMLDocumentEvents == riid )
	{
        *ppv = this;
	}
	
	if ( NULL != *ppv )
    {
        ((LPUNKNOWN)*ppv)->AddRef();
        return NOERROR;
    }

    return m_pUnkOuter->QueryInterface( riid, ppv );
}


STDMETHODIMP_(ULONG) CImpIDispatch::AddRef(void)
{
    ++m_cRef;
    return m_pUnkOuter->AddRef();
}

STDMETHODIMP_(ULONG) CImpIDispatch::Release(void)
{
    --m_cRef;
    return m_pUnkOuter->Release();
}


//IDispatch
STDMETHODIMP CImpIDispatch::GetTypeInfoCount(UINT* /*pctinfo*/)
{
	return E_NOTIMPL;
}

STDMETHODIMP CImpIDispatch::GetTypeInfo(/* [in] */ UINT /*iTInfo*/,
            /* [in] */ LCID /*lcid*/,
            /* [out] */ ITypeInfo** /*ppTInfo*/)
{
	return E_NOTIMPL;
}

STDMETHODIMP CImpIDispatch::GetIDsOfNames(
            /* [in] */ REFIID /*riid*/,
            /* [size_is][in] */ LPOLESTR* /*rgszNames*/,
            /* [in] */ UINT /*cNames*/,
            /* [in] */ LCID /*lcid*/,
            /* [size_is][out] */ DISPID* /*rgDispId*/)
{
	return E_NOTIMPL;
}

STDMETHODIMP CImpIDispatch::Invoke(
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID /*riid*/,
            /* [in] */ LCID /*lcid*/,
            /* [in] */ WORD /*wFlags*/,
            /* [out][in] */ DISPPARAMS* pDispParams,
            /* [out] */ VARIANT* /*pVarResult*/,
            /* [out] */ EXCEPINFO* /*pExcepInfo*/,
            /* [out] */ UINT* puArgErr)
{
	// Listen for the MouseDown event and log the X Y coordinates

	if ( dispIdMember == DISPID_HTMLDOCUMENTEVENTS_ONMOUSEDOWN )
	{

		// Let's get hold of the event object to find out what the x and y coordinates of the event were.

		// First let's get the doc
		IUnknown* lpUnk = m_pView->m_pSite->GetObjectUnknown();

		if ( lpUnk != NULL )
		{
			HRESULT         hr;

			// Then, request the "document" object from the object
			IHTMLDocument2* pHTMLDocument2;
			hr = lpUnk->QueryInterface(IID_IHTMLDocument2, (void **)&pHTMLDocument2);
			if ( SUCCEEDED( hr ) )
			{
				// Get the window object
				IHTMLWindow2* pWindow;
				hr = pHTMLDocument2->get_parentWindow( &pWindow );
				if ( SUCCEEDED( hr ) )
				{
					// Get the event object
					IHTMLEventObj* pEventObj;
					hr = pWindow->get_event( &pEventObj );
					if ( SUCCEEDED( hr ) )
					{
						long x, y;
						// get x and y
						pEventObj->get_x( &x );

						pEventObj->get_y( &y );

						CMainFrame* pFrame = (CMainFrame*)m_pView->GetTopLevelFrame();

						pFrame->m_nXPos = x;

						pFrame->m_nYPos = y;

						pEventObj->Release();
					}
					pWindow->Release();
				}
				pHTMLDocument2->Release();
			}
		}
	}

	return S_OK;
}
