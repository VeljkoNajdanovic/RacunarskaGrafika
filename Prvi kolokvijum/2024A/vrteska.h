
// vrteska.h : main header file for the vrteska application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CvrteskaApp:
// See vrteska.cpp for the implementation of this class
//

class CvrteskaApp : public CWinApp
{
public:
	CvrteskaApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CvrteskaApp theApp;
