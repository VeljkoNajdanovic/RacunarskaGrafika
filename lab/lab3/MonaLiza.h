
// MonaLiza.h : main header file for the MonaLiza application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CMonaLizaApp:
// See MonaLiza.cpp for the implementation of this class
//

class CMonaLizaApp : public CWinApp
{
public:
	CMonaLizaApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CMonaLizaApp theApp;
