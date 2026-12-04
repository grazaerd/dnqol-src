#include <d3dx9math.h>
#include <cstdint>
#include <memory>

#include "../state.hpp"
#include "fov.hpp"
#include "polyhook2/PE/IatHook.hpp"
#include <numbers>

std::unique_ptr<PLH::IatHook> fovhook;
std::uint64_t fovcb = 0ULL;

D3DXMATRIX* HookedD3DXMatrixPerspectiveFovLH(D3DXMATRIX* pOut,[[maybe_unused]] FLOAT fovy, FLOAT Aspect, FLOAT zn, FLOAT zf) {
    static constexpr float calculation = std::numbers::pi_v<float> / 180.0F;
    if (ST::CamFOV) {
        fovy = ST::FOV * calculation;
    }
	return PLH::FnCast(fovcb, &D3DXMatrixPerspectiveFovLH)(pOut, fovy, Aspect, zn, zf);
}

void FOV::Hook() {
    fovhook = std::make_unique<PLH::IatHook>(static_cast<std::string>("d3dx9_31.dll"),
                                             static_cast<std::string>("D3DXMatrixPerspectiveFovLH"),
                                             std::bit_cast<uint64_t>(&HookedD3DXMatrixPerspectiveFovLH),
                                             &fovcb,
                                             L"");
    if (!fovhook->hook()) {
        fovhook = std::make_unique<PLH::IatHook>(static_cast<std::string>("d3dx9_43.dll"),
                                                 static_cast<std::string>("D3DXMatrixPerspectiveFovLH"),
                                                 std::bit_cast<uint64_t>(&HookedD3DXMatrixPerspectiveFovLH),
                                                 &fovcb,
                                                 L"");
        fovhook->hook();
    }
}
