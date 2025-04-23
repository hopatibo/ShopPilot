#include "stdafx.h"
#include ".\formviewex.h"

#include "resource.h"
#include "ArtikelOptionenView.h"
#include "IstoolRVKunden.h"
#include "IstoolRVOrder.h"
#include "IstoolRVSubkat.h"
#include "IstoolRVKip.h"

CFormViewEx::CFormViewEx(UINT nIDTemplate) : CFormView(nIDTemplate)
{
}

CFormViewEx::~CFormViewEx(void)
{
}

BOOL CFormViewEx::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		SHORT s = ::GetAsyncKeyState(VK_CONTROL);
		TRACE("*** CFormViewEx (%s) ctrl=%i vk=%i\n", GetRuntimeClass()->m_lpszClassName, s, pMsg->wParam);
		if (s != 0) {
			int state = 0; // Prev: -1 | Next: 1 | Weder noch: 0
			
			switch (pMsg->wParam) {
			case VK_UP: state = -1; break;
			case VK_DOWN: state = 1; break;
			default: state = 0; break;
			}

			if ((this->IsKindOf(RUNTIME_CLASS(CArtikelOptionenView))) && state) {
				if (state == 1)		((CArtikelOptionenView*)this)->OnNext();				
				if (state == -1)	((CArtikelOptionenView*)this)->OnPrev();
			} else if ((this->IsKindOf(RUNTIME_CLASS(CIstoolRVKunden))) && state) {
				if (state == 1)		((CIstoolRVKunden*)this)->OnNext();
				if (state == -1)	((CIstoolRVKunden*)this)->OnPrev();
			} else if ((this->IsKindOf(RUNTIME_CLASS(CIstoolRVOrder))) && state) {
				if (state == 1)		((CIstoolRVOrder*)this)->OnNext();
				if (state == -1)	((CIstoolRVOrder*)this)->OnPrev();
			} else if ((this->IsKindOf(RUNTIME_CLASS(CIstoolRVSubkat))) && state) {
				if (state == 1)		((CIstoolRVSubkat*)this)->OnNext();
				if (state == -1)	((CIstoolRVSubkat*)this)->OnPrev();
			} else if ((this->IsKindOf(RUNTIME_CLASS(CIstoolRVKip))) && state) {
				if (state == 1)		((CIstoolRVKip*)this)->OnNext();
				if (state == -1)	((CIstoolRVKip*)this)->OnPrev();
			} 

			// Nötig, damit andere Tastenkombinationen mit CTRL oder AltGr funktionieren
			if (!state) return CFormView::PreTranslateMessage(pMsg);
			else {
				this->SetFocus(); // Damit Fokus nich verloren geht, sobald ein Button deaktiviert wird
				return 1;
			}
		}
	}	

	return CFormView::PreTranslateMessage(pMsg);
}
