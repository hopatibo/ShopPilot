// FtpTrCtl.cpp : implementation file
//

// This is a part of the Microsoft Foundation Classes C++ library.
// Copyright (C) 1992-1997 Microsoft Corporation
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Microsoft Foundation Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding the
// Microsoft Foundation Classes product.

#include "stdafx.h"
#include "FTPtrCtl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFtpTrCtl

CFtpTrCtl::CFtpTrCtl()
{
	// m_pFtpConnection holds a pointer to an FTP connection
	// that is maintained by CFTPTREEDlg.
	m_pFtpConnection = NULL;
}

CFtpTrCtl::~CFtpTrCtl()
{
}


BEGIN_MESSAGE_MAP(CFtpTrCtl, CTreeCtrl)
	//{{AFX_MSG_MAP(CFtpTrCtl)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFtpTrCtl message handlers

void CFtpTrCtl::OnDestroy()
{
;
}


void CFtpTrCtl::PopulateTree(CFtpConnection* pConnection, const CString& strDir)
{
	CWaitCursor cursor;	// this will automatically display a wait cursor

	// Make sure tree is empty before (re)populating it
	DeleteAllItems();

	m_pFtpConnection = pConnection;

	// insert the the root into the tree struct
	TV_INSERTSTRUCT tvstruct;
	HTREEITEM hThisItem;

	tvstruct.hParent = NULL;
	tvstruct.hInsertAfter = TVI_LAST;
	tvstruct.item.iImage = 1;
	tvstruct.item.iSelectedImage = 1;
	tvstruct.item.mask = TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_TEXT;

	// expand as far as was indicated in strDir
	// prepare to find all the files in the specified directory
	CString strSearchDir = strDir + _T("/*");


	CFtpFileFind ftpFind(m_pFtpConnection);

	BOOL bContinue = ftpFind.FindFile(strSearchDir);
	if (!bContinue)
	{
		// the directory is empty; just close up and return.
		ftpFind.Close();
		return;
	}

	BOOL bDir = FALSE;
	CString strFileName;

	while (bContinue) // set up and insert a tvstruct for each item in the directory
	{
		// FindNextFile muxt be called before info can be gleaned from ftpFind
		bContinue = ftpFind.FindNextFile();
		strFileName = ftpFind.GetFileName();

		if (ftpFind.IsDirectory())
		{
			// found a directory.  MUST find out if it has a child, and if so

			bDir = TRUE;

			tvstruct.item.iImage = 1;
			tvstruct.item.iSelectedImage = 1;
		}
		else
		{

			tvstruct.item.iImage = 2;
			tvstruct.item.iSelectedImage = 2;
		}

		tvstruct.hParent = NULL;
		tvstruct.hInsertAfter = TVI_LAST;
		tvstruct.item.pszText = (LPTSTR)(LPCTSTR)strFileName;	// GetFileName() returns a CString
		tvstruct.item.mask = TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_TEXT;

		hThisItem = InsertItem(&tvstruct);

	} 
	ftpFind.Close();
}

