
// PripremaView.cpp : implementation of the CPripremaView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "Priprema.h"
#endif

#include "PripremaDoc.h"
#include "PripremaView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


	
// CPripremaView

IMPLEMENT_DYNCREATE(CPripremaView, CView)

BEGIN_MESSAGE_MAP(CPripremaView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	//ON_BN_CLICKED(1001, &CPripremaView::OnToggleGrid)
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CPripremaView construction/destruction

CPripremaView::CPripremaView() noexcept
{
	// TODO: add construction code here

}

CPripremaView::~CPripremaView()
{
}

BOOL CPripremaView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

//void CPripremaView::OnInitialUpdate()
//{
//	CView::OnInitialUpdate();
//
//	// Kreiramo dugme
//	m_btnToggleGrid.Create(
//		_T("ISKLJUCI GRID (MREZU)"),
//		WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
//		CRect(10, 510, 220, 540),
//		this,
//		1001
//	);
//}
//
//// CPripremaView drawing
//
//void CPripremaView::OnToggleGrid()
//{
//	m_showGrid = !m_showGrid;
//
//	if (m_showGrid)
//		m_btnToggleGrid.SetWindowText(_T("ISKLJUCI GRID (MREZU)"));
//	else
//		m_btnToggleGrid.SetWindowText(_T("UKLJUCI GRID (MREZU)"));
//
//	Invalidate();
//	UpdateWindow();
//}

void CPripremaView::DrawRegularPolygon(CDC* pDC, int centerX, int centerY, int radius, int numSides, double rotationAngle)
{
	if (numSides < 3) return;

	CPoint* points = new CPoint[numSides];

	double angleStep = 2.0 * 3.14159265358979323846 / numSides;

	for (int i = 0; i < numSides; i++)
	{
		double angle = i * angleStep + rotationAngle;
		points[i].x = centerX + (int)(radius * cos(angle));
		points[i].y = centerY + (int)(radius * sin(angle));
	}

	pDC->Polygon(points, numSides);

	delete[] points;

}

void CPripremaView::OnDraw(CDC* pDC)
{
	CPripremaDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	CPen Pen(PS_SOLID, 1, RGB(255, 255, 255));
	CPen* oldpen = pDC->SelectObject(&Pen);
	CBrush brushgrid(RGB(210, 210, 210));
	CBrush* oldbrush = pDC->SelectObject(&brushgrid);

	pDC->Rectangle(0, 0, 500, 500);


	// TODO: add draw code for native data here
	int gridCells = 20;
	int gridHeight = 500;
	int gridWidth = 500;
	int cellSize = gridWidth / gridCells;

	
	
	// pozadina i zuti trougao
	
	//CPen redPen(PS_SOLID, 5, RGB(0, 0, 255));
	//CPen* oldPen = pDC->SelectObject(&redPen);
	//
	//CPoint triangle0[3];
	//triangle0[0] = CPoint(7 * cellSize, 7 * cellSize);
	//triangle0[1] = CPoint(13 * cellSize, 7 * cellSize);
	//triangle0[2] = CPoint(13 * cellSize, 1 * cellSize);
	//pDC->Polygon(triangle0, 3);

	CPen bluePen(PS_SOLID, 5, RGB(0, 0, 255));
	CPen* oldPen = pDC->SelectObject(&bluePen);
	CBrush orangeBrush(RGB(255, 165, 0));
	CBrush* oldBrush = pDC->SelectObject(&orangeBrush);

	CPoint triangle0[3];
	triangle0[0] = CPoint(3.4 * cellSize, 1 * cellSize);
	triangle0[1] = CPoint(16.6 * cellSize, 1 * cellSize);
	triangle0[2] = CPoint(10 * cellSize, 7.5 * cellSize);
	pDC->Polygon(triangle0, 3);
	pDC->SelectObject(&oldbrush);

	CBrush purpleBrush(RGB(128, 0, 128));
	oldBrush = pDC->SelectObject(&purpleBrush);

	CPoint triangle1[3];
	triangle1[0] = CPoint(5.3 * cellSize, 3 * cellSize);
	triangle1[1] = CPoint(5.3 * cellSize, 7.5 * cellSize);
	triangle1[2] = CPoint(10 * cellSize, 7.5 * cellSize);
	pDC->Polygon(triangle1, 3);
	pDC->SelectObject(&oldbrush);

	CBrush yellowBrush(RGB(255, 255, 0));
	oldBrush = pDC->SelectObject(&yellowBrush);
	pDC->Rectangle(5.3 * cellSize, 7.5 * cellSize, 10 * cellSize, 12.5 * cellSize);
	pDC->SelectObject(&oldbrush);

	CBrush greenBrush(RGB(0, 255, 0));
	oldBrush = pDC->SelectObject(&greenBrush);

	CPoint triangle2[3];
	triangle2[0] = CPoint(5.3 * cellSize, 12.5 * cellSize);
	triangle2[1] = CPoint(5.3 * cellSize, 17 * cellSize);
	triangle2[2] = CPoint(10 * cellSize, 12.5 * cellSize);
	pDC->Polygon(triangle2, 3);
	pDC->SelectObject(&oldbrush);

	CBrush pinkBrush(RGB(255, 192, 203));
	oldBrush = pDC->SelectObject(&pinkBrush);

	CPoint triangle3[3];
	triangle3[0] = CPoint(3.4 * cellSize, 19 * cellSize);
	triangle3[1] = CPoint(10 * cellSize, 12.5 * cellSize);
	triangle3[2] = CPoint(16.6 * cellSize, 19 * cellSize);
	pDC->Polygon(triangle3, 3);
	pDC->SelectObject(&oldbrush);

	CBrush hatchedBrush(HS_BDIAGONAL, RGB(0, 0, 255));
	oldbrush = pDC->SelectObject(&hatchedBrush);

	CPoint object0[4];
	object0[0] = CPoint(10 * cellSize, 12.5 * cellSize);
	object0[1] = CPoint(14.7 * cellSize, 7.5 * cellSize);
	object0[2] = CPoint(14.7 * cellSize, 3 * cellSize);
	object0[3] = CPoint(10 * cellSize, 7.5 * cellSize);
	pDC->Polygon(object0, 4);
	pDC->SelectObject(&oldbrush);

	CBrush redBrush(RGB(255, 0, 0));
	oldBrush = pDC->SelectObject(&redBrush);

	CPoint triangle4[3];
	triangle4[0] = CPoint(10 * cellSize, 12.5 * cellSize);
	triangle4[1] = CPoint(14.7 * cellSize, 7.5 * cellSize);
	triangle4[2] = CPoint(14.7 * cellSize, 17 * cellSize);
	pDC->Polygon(triangle4, 3);
	pDC->SelectObject(&oldbrush);
	pDC->SelectObject(oldpen);

	

	CPen bluePen1(PS_SOLID, 3, RGB(0, 0, 255));
	oldPen = pDC->SelectObject(&bluePen1);
	const double PI = 3.14159265358979323846;

	pDC->SelectStockObject(NULL_BRUSH);
	DrawRegularPolygon(pDC, 10 * cellSize, 3.7 * cellSize, 1.2* cellSize, 4, 0);
	//// pdc centarx, centary, poluprecnik, broj stranica, ugao rotacije
	pDC->SelectStockObject(NULL_BRUSH);
	DrawRegularPolygon(pDC, 6.6 * cellSize, 6.2 * cellSize, 0.6 * cellSize, 7, 0);

	pDC->SelectStockObject(NULL_BRUSH);
	DrawRegularPolygon(pDC, 6.6 * cellSize, 13.6 * cellSize, 0.6 * cellSize, 8, 0);

	pDC->SelectStockObject(NULL_BRUSH);
	DrawRegularPolygon(pDC, 12.6 * cellSize, 12.4 * cellSize, 1 * cellSize, 6, 0);

	pDC->SelectStockObject(NULL_BRUSH);
	DrawRegularPolygon(pDC, 10 * cellSize, 16.1 * cellSize, 1.2 * cellSize, 5, 0);
	pDC->SelectObject(oldPen);


	if (m_showGrid)
	{
		CPen gridPen(PS_SOLID, 1, RGB(220, 220, 220));
		oldPen = pDC->SelectObject(&gridPen);

		for (int i = 0; i <= gridCells; i++)
		{
			int x = i * cellSize;
			pDC->MoveTo(x, 0);
			pDC->LineTo(x, gridHeight);
		}
		for (int i = 0; i <= gridCells; i++)
		{
			int y = i * cellSize;
			pDC->MoveTo(0, y);
			pDC->LineTo(gridWidth, y);
		}
		pDC->SelectObject(oldPen);
	}
	pDC->SelectObject(oldPen);
	pDC->SelectObject(oldbrush);
	

	

}


// CPripremaView printing

BOOL CPripremaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CPripremaView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CPripremaView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CPripremaView diagnostics

#ifdef _DEBUG
void CPripremaView::AssertValid() const
{
	CView::AssertValid();
}

void CPripremaView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CPripremaDoc* CPripremaView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CPripremaDoc)));
	return (CPripremaDoc*)m_pDocument;
}
#endif //_DEBUG


// CPripremaView message handlers


void CPripremaView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == 'N' || nChar == 'n')
	{
		m_showGrid = !m_showGrid;
		Invalidate();
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
