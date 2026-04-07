class GridDialog
{
public:

	friend BOOL CALLBACK gridProc(HWND, UINT, WPARAM, LPARAM);

	void show(void);

private:

	HWND hGrid;

	int tempGrid;
	int tempMinMag;

	void changeGrid(void);
	void handleUpDown(void);
	void paint(void);

	BOOL gridProc(HWND, UINT, WPARAM, LPARAM);
};

BOOL CALLBACK gridProc(HWND, UINT, WPARAM, LPARAM);

extern GridDialog gridDialog;

