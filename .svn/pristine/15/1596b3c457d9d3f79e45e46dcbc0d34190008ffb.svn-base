// Admin.h: Schnittstelle für die Klasse CAdmin.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ADMIN_H__D474D583_59A6_4252_9723_8DE4831E7FC6__INCLUDED_)
#define AFX_ADMIN_H__D474D583_59A6_4252_9723_8DE4831E7FC6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxtempl.h>
#include "AdmUserList.h"

#define ADM_OPENPROJECT		1
#define ADM_SAVECATALOG		2
#define ADM_DOWNLOAD		4
#define ADM_CATALOGIMPORT	8
#define ADM_USERIMPORT		16
#define ADM_SUBCATIMPORT	32
#define ADM_UPLOAD			64
#define ADM_ORDEREXPORT		128
#define ADM_STATEXPORT		256
#define ADM_USERADMIN		512
#define ADM_MODIFYCATALOG	1024
#define ADM_MODIFYUSER		2048
#define ADM_MODIFYORDER		4096

#define PRIVFILE "\\sp-privileges.is2"

class CAdmUser;

class CAdmin 
{
public:
	CAdmin();
	virtual ~CAdmin();

	CString GetFilenames(CString PathName);
	BOOL RegisterUser();
	BOOL UnRegisterUser();
	BOOL OperationAllowed(unsigned int op);
	BOOL ExclusiveOpenAllowed();
	BOOL UserOpenAllowed(CString user, CString &buffer);
	
	static CTypedPtrList < CObList, CAdmUser*> users;
	static int GetUserGroups(CString uname = "");
	static CString GetUserGroupsString(CString uname = "");
	static CStringList activeuser_list;
	static CString userstring;

private:
	CString LockFile;
	CString OldLockFile;
	BOOL LockFileChanged;

	CString ProjectDir;

	BOOL m_bActiveSession;

};

#endif // !defined(AFX_ADMIN_H__D474D583_59A6_4252_9723_8DE4831E7FC6__INCLUDED_)
