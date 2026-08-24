#include <windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <stdio.h>

#pragma comment(lib, "ole32.lib")

float GetCurrentVolume(IAudioEndpointVolume *pVolume) {
    float currentVolume = 0.0f;
    pVolume->GetMasterVolumeLevelScalar(&currentVolume);
    return currentVolume;
}

int main() {
    CoInitialize(NULL);

    IMMDeviceEnumerator *pEnumerator = NULL;
    IMMDevice *pDevice = NULL;
    IAudioEndpointVolume *pEndpointVolume = NULL;

    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL,
                                  __uuidof(IMMDeviceEnumerator), (void**)&pEnumerator);
    if (FAILED(hr)) {
        printf("Failed to create device enumerator.\n");
        return 1;
    }

    hr = pEnumerator->GetDefaultAudioEndpoint(eCapture, eConsole, &pDevice);
    if (FAILED(hr)) {
        printf("Microphone not found.\n");
        pEnumerator->Release();
        CoUninitialize();
        return 1;
    }

    hr = pDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, NULL, (void**)&pEndpointVolume);
    if (FAILED(hr)) {
        printf("Failed to access audio settings.\n");
        pDevice->Release();
        pEnumerator->Release();
        CoUninitialize();
        return 1;
    }

    float originalVolume = GetCurrentVolume(pEndpointVolume);
    BOOL originalMute = FALSE;
    pEndpointVolume->GetMute(&originalMute);

    printf("Current microphone volume: %.0f%%\n", originalVolume * 100);

    float inputVolume = 0.0f;
    printf("Enter desired volume (0.0 to 1.0): ");
    if (scanf("%f", &inputVolume) != 1) {
        printf("Invalid input. Please enter a number.\n");
        pEndpointVolume->Release();
        pDevice->Release();
        pEnumerator->Release();
        CoUninitialize();
        return 1;
    }

    if (inputVolume < 0.0f) inputVolume = 0.0f;
    if (inputVolume > 1.0f) inputVolume = 1.0f;

    hr = pEndpointVolume->SetMasterVolumeLevelScalar(inputVolume, NULL);
    if (SUCCEEDED(hr))
        printf("Microphone volume set to %.0f%%.\n", inputVolume * 100);
    else
        printf("Failed to set microphone volume.\n");

    pEndpointVolume->SetMute(FALSE, NULL);

    printf("Press Enter to restore original volume and exit...");
    getchar();
    getchar();

    pEndpointVolume->SetMasterVolumeLevelScalar(originalVolume, NULL);
    pEndpointVolume->SetMute(originalMute, NULL);
    printf("Original volume restored (%.0f%%).\n", originalVolume * 100);

    pEndpointVolume->Release();
    pDevice->Release();
    pEnumerator->Release();
    CoUninitialize();

    return 0;
}