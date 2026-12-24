#include <filesystem>
#include <Windows.h>
#include <string>

std::filesystem::path get_exe_path()
{
	// Grow the buffer until the whole path fits; a fixed MAX_PATH buffer
	// silently truncates longer install paths.
	std::wstring buffer(MAX_PATH, L'\0');
	for (;;)
	{
		const auto length = GetModuleFileNameW(NULL, buffer.data(), static_cast<DWORD>(buffer.size()));
		if (length == 0)
			return {};
		if (length < buffer.size())
		{
			buffer.resize(length);
			break;
		}
		if (buffer.size() >= 32768)
			return {};
		buffer.resize(buffer.size() * 2);
	}
	return std::filesystem::path(buffer).parent_path();
}

std::filesystem::path find_api_directory()
{
	return get_exe_path()/"ArkApi";
}

std::filesystem::path find_dll()
{
	return find_api_directory()/"AsaApi.dll";
}

std::filesystem::path get_sys_path()
{
	wchar_t sys_dir[MAX_PATH];
	GetSystemDirectoryW(sys_dir, MAX_PATH);
	return sys_dir;
}

std::filesystem::path find_vdll()
{
	return get_sys_path()/"Version.dll";
}

HINSTANCE m_hinst_version_dll = nullptr;
HINSTANCE m_hinst_asa_api_dll = nullptr;
extern "C" UINT_PTR mProcs[17]{ 0 };

LPCSTR import_names[] = {
	"GetFileVersionInfoA", "GetFileVersionInfoByHandle", "GetFileVersionInfoExA", "GetFileVersionInfoExW",
	"GetFileVersionInfoSizeA", "GetFileVersionInfoSizeExA", "GetFileVersionInfoSizeExW", "GetFileVersionInfoSizeW",
	"GetFileVersionInfoW", "VerFindFileA", "VerFindFileW", "VerInstallFileA", "VerInstallFileW", "VerLanguageNameA",
	"VerLanguageNameW", "VerQueryValueA", "VerQueryValueW"
};

// The API's own log doesn't exist when it can't be loaded, so the reason goes into a file of its own
void report_failure(const char* reason, DWORD error)
{
	SYSTEMTIME time{};
	GetLocalTime(&time);

	char message[1024];
	const int length = wsprintfA(message, "%04u-%02u-%02u %02u:%02u:%02u  %s (error %lu)\r\n", time.wYear, time.wMonth,
		time.wDay, time.wHour, time.wMinute, time.wSecond, reason, error);

	OutputDebugStringA(message);

	const std::wstring log_dir = (get_exe_path()/"logs").native();
	CreateDirectoryW(log_dir.c_str(), nullptr);

	const HANDLE file = CreateFileW((log_dir + L"\\AsaApiLoader.log").c_str(), FILE_APPEND_DATA, FILE_SHARE_READ, nullptr,
		OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (file == INVALID_HANDLE_VALUE)
		return;

	DWORD written = 0;
	WriteFile(file, message, length, &written, nullptr);
	CloseHandle(file);
}

// Without the API the server still starts, the same as without this DLL. Refusing would only show the operator a Windows
// error code, because this runs while the server is being loaded.
void load_api()
{
	const std::wstring dll_name = find_dll().native();
	m_hinst_asa_api_dll = LoadLibraryW(dll_name.c_str());
	if (m_hinst_asa_api_dll == nullptr)
	{
		const DWORD error = GetLastError();
		const bool missing = GetFileAttributesW(dll_name.c_str()) == INVALID_FILE_ATTRIBUTES;
		report_failure(missing
			? "ArkApi\\AsaApi.dll is missing. The server runs without the API and its plugins"
			: "ArkApi\\AsaApi.dll could not be loaded. The server runs without the API and its plugins. "
			  "Error 126 or 127 usually means that the Visual C++ runtime is missing or too old", error);
		return;
	}

	using InitFuncType = void (*)();
	const auto init_api = reinterpret_cast<InitFuncType>(reinterpret_cast<void*>(GetProcAddress(m_hinst_asa_api_dll, "InitApi")));
	if (init_api == nullptr)
	{
		report_failure("ArkApi\\AsaApi.dll has no InitApi, so it isn't a version this DLL can start. "
			"The server runs without the API and its plugins", GetLastError());
		return;
	}

	init_api();
}

BOOL WINAPI DllMain(HINSTANCE hinst_dll, DWORD fdw_reason, LPVOID)
{
	if (fdw_reason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(hinst_dll);

		std::wstring vdllName = find_vdll().native();
		m_hinst_version_dll = LoadLibraryW(vdllName.c_str());
		if (m_hinst_version_dll == nullptr)
			return FALSE;

		for (int i = 0; i < 17; i++)
		{
			mProcs[i] = reinterpret_cast<UINT_PTR>(GetProcAddress(m_hinst_version_dll, import_names[i]));
		}

		load_api();
	}

	return TRUE;
}

extern "C" void GetFileVersionInfoA_wrapper();
extern "C" void GetFileVersionInfoByHandle_wrapper();
extern "C" void GetFileVersionInfoExA_wrapper();
extern "C" void GetFileVersionInfoExW_wrapper();
extern "C" void GetFileVersionInfoSizeA_wrapper();
extern "C" void GetFileVersionInfoSizeExA_wrapper();
extern "C" void GetFileVersionInfoSizeExW_wrapper();
extern "C" void GetFileVersionInfoSizeW_wrapper();
extern "C" void GetFileVersionInfoW_wrapper();
extern "C" void VerFindFileA_wrapper();
extern "C" void VerFindFileW_wrapper();
extern "C" void VerInstallFileA_wrapper();
extern "C" void VerInstallFileW_wrapper();
extern "C" void VerLanguageNameA_wrapper();
extern "C" void VerLanguageNameW_wrapper();
extern "C" void VerQueryValueA_wrapper();
extern "C" void VerQueryValueW_wrapper();
