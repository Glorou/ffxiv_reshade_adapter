/*
 * Copyright (C) 2025 Patrick Mours
 * SPDX-License-Identifier: BSD-3-Clause OR MIT
 */

#include <imgui.h>
#include <reshade.hpp>
#include <shellapi.h>
#include <ShlObj.h>
#include <filesystem>
#include <vector>
#include <fstream>
#include <algorithm>
#include <d3d11.h>
#include <d3d11_3.h>
#include <wrl/client.h>
#include "utils.h"
#include "defns.h"

using namespace Microsoft::WRL;
using namespace reshade::api;

HINSTANCE g_hGameInstance = GetModuleHandleW(nullptr);

#pragma pack(push, 1)



#pragma pack(pop)
static RenderTargetManager** GetRtm() {
	std::uintptr_t moduleoffset = 0;

	moduleoffset = utils::signature_finder()
		.look_in(utils::loaded_module(g_hGameInstance), ".text")
		.look_for_hex("48 8B 05 ?? ?? ?? ?? 8B 7B")
		.find_one()
		.get_as<std::uintptr_t>();

	const auto offset = *reinterpret_cast<const std::int32_t*>(moduleoffset + 3);

	return reinterpret_cast<RenderTargetManager**>(moduleoffset + 7 + offset);
}

RenderTargetManager* rtm = nullptr;

ID3D11ShaderResourceView1* ShaderResourceView = nullptr;

/*static void on_screenshot(reshade::api::effect_runtime *runtime, const char *path_string)
{
	std::ifstream shaders_file("compute.cso");
	const std::vector<char> shaders_data { std::istreambuf_iterator<char>(shaders_file), std::istreambuf_iterator<char>() };

	ComPtr<ID3D11DeviceContext3> ctx;
	ComPtr<ID3D11ComputeShader> CS;
	ID3D11RenderTargetView* rtv;
	ComPtr<ID3D11Resource> res;


	reshade::api::shader_desc computeShader = { shaders_data.data(), shaders_data.size(), "csMain" };



	reshade::api::pipeline_subobject subobjects[1];
	subobjects[0] = { reshade::api::pipeline_subobject_type::compute_shader, 1, &computeShader };

	reshade::api::pipeline pipeline;
	runtime->get_device()->create_pipeline(reshade::api::pipeline_layout {}, std::size(subobjects), subobjects, &pipeline);


	ID3D11Device3 *dev = reinterpret_cast<ID3D11Device3 *> (runtime->get_device());
	reshade::api::resource reres = { reinterpret_cast<uint64_t>(res) };

	dev->GetImmediateContext3(&ctx);
	ctx->OMGetRenderTargets(4, &rtv, NULL);
	rtv->GetResource(&res);

	runtime->get_device()->create_resource_view(res)

	const std::wstring path = std::filesystem::u8path(path_string).wstring();

	const HDROP drop_handle = static_cast<HDROP>(GlobalAlloc(GHND, sizeof(DROPFILES) + (path.size() + 1 + 1) * sizeof(WCHAR))); // Terminated with two zero characters
	if (drop_handle != nullptr)
	{
		const LPDROPFILES drop_data = static_cast<LPDROPFILES>(GlobalLock(drop_handle));
		if (drop_data != nullptr)
		{
			drop_data->pFiles = sizeof(DROPFILES);
			drop_data->fWide = TRUE;

			std::memcpy(reinterpret_cast<LPBYTE>(drop_data) + drop_data->pFiles, path.c_str(), path.size() * sizeof(WCHAR));

			GlobalUnlock(drop_handle);

			EmptyClipboard();
			if (SetClipboardData(CF_HDROP, drop_handle) == nullptr)
				GlobalFree(drop_handle);
		}
		else
		{
			GlobalFree(drop_handle);
		}
	}

	CloseClipboard();
}
*/

static void on_present(reshade::api::effect_runtime* runtime)
{


}

static void on_reloaded_effects(reshade::api::effect_runtime* runtime) {


}

static void PushTextures(reshade::api::effect_runtime* runtime) {

}

//See https://reshade.me/forum/addons-discussion/8442-providing-game-data-to-reshade?start=0#44674
static void on_begin_effects(reshade::api::effect_runtime* runtime, reshade::api::command_list* cmd_list, reshade::api::resource_view rtv, reshade::api::resource_view rtv_srgb) {

	if (rtm != nullptr) {
		//Content mask
		reshade::api::resource_view content_mask = { reinterpret_cast<uintptr_t>(rtm->GBuffers[3]->D3D11ShaderResourceView) };
		runtime->update_texture_bindings("FFXIV_CONTENT_MASK", content_mask, reshade::api::resource_view{ 0 });
		//Worldspace normals
		reshade::api::resource_view worldspace_norm = { reinterpret_cast<uintptr_t>(rtm->GBuffers[0]->D3D11ShaderResourceView) };
		runtime->update_texture_bindings("FFXIV_WORLDSPACE_NORM", worldspace_norm, reshade::api::resource_view{ 0 });
	}

}


static void draw_settings_overlay(effect_runtime* runtime)
{
	if (rtm == nullptr) {
		rtm = *GetRtm();
	}
	ImGui::Text("RTM: %p", rtm);
	ImGui::Text("Tex: %p", rtm->GBuffers[3]);
	ImGui::Text("Game address: %p", utils::loaded_module(g_hGameInstance).address());
	if (ImGui::Button("Confirm")) {
		rtm = *GetRtm();
		//add = (void*) std::stoll(address, 0, 16);
	}
}


extern "C" __declspec(dllexport) const char* NAME = "FFXIV Reshade Adapter";

BOOL APIENTRY DllMain(HMODULE hModule, DWORD fdwReason, LPVOID)
{
	switch (fdwReason)
	{
	case DLL_PROCESS_ATTACH:
		if (!reshade::register_addon(hModule))
			return FALSE;
		rtm = *GetRtm();
		reshade::register_overlay(nullptr, draw_settings_overlay);
		reshade::register_event<reshade::addon_event::reshade_begin_effects>(on_begin_effects);
		break;
	case DLL_PROCESS_DETACH:
		reshade::unregister_overlay(nullptr, draw_settings_overlay);
		reshade::unregister_addon(hModule);
		break;
	}

	return TRUE;
}
