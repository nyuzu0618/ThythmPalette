#include "DxLib.h"
#include "App.h"

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
	App app;
	if (!app.Init())
	{
		app.Finalize();
		return -1;
	}
	app.Run();
	app.Finalize();
	return 0;
}
