#ifndef DX12_TYPES_H
#define DX12_TYPES_H


#include <stdbool.h>
#include <windows.h>
#include <d3d12.h>
#include <dxgi1_4.h>
#include <d3dcompiler.h>

#define SAFE_RELEASE(p) do { if (p) { (p)->Release(); (p) = nullptr; } } while (0)
#define CHECK(x) do { HRESULT _hr = (x); if (FAILED(_hr)) { \
printf("FAILED: %s (0x%08lx) line %d\n", #x, (unsigned long)_hr, __LINE__); exit(1); } } while (0)


struct DX_PSO
{
    bool nothing;
};

struct DX_Buffer
{
    bool nothing;
};

struct DX_Texture
{
    bool nothing;
};

struct DX_Barrier_Memory
{
    bool nothing;
};

struct DX_Barrier_Buffer
{
    bool nothing;
};

struct DX_Barrier_Image
{
    bool nothing;
};


struct DX_Semaphore
{
    bool nothing;
};

struct DX_Fence
{
    bool nothing;
};

static const UINT FRAME_COUNT = 2;


typedef struct DX12_Renderer
{
    bool is_init;

    ID3D12Device* g_device;
    ID3D12CommandQueue* g_queue;
    IDXGISwapChain3* g_swapchain;
    ID3D12DescriptorHeap* g_rtv_heap;
    ID3D12Resource* g_targets[FRAME_COUNT];
    ID3D12CommandAllocator* g_allocator;
    ID3D12GraphicsCommandList* g_list;
    ID3D12Fence* g_fence;
    HANDLE g_fence_event;
    UINT64 g_fence_value;
    UINT g_rtv_size;
    UINT g_width;
    UINT g_height;
} DX12_Renderer;

void test()
{
        HINSTANCE inst = GetModuleHandleA(nullptr);

    WNDCLASSA wc = {};
    wc.style         = CS_OWNDC;
    wc.lpfnWndProc   = wnd_proc;
    wc.hInstance     = inst;
    wc.hCursor       = LoadCursorA(nullptr, IDC_ARROW);
    wc.lpszClassName = "dx12_triangle";
    RegisterClassA(&wc);

    RECT rect = {0, 0, (LONG)g_width, (LONG)g_height};
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    HWND hwnd = CreateWindowA("dx12_triangle", "DX12 Triangle", WS_OVERLAPPEDWINDOW,
                              CW_USEDEFAULT, CW_USEDEFAULT,
                              rect.right - rect.left, rect.bottom - rect.top,
                              nullptr, nullptr, inst, nullptr);
    if (!hwnd) { printf("CreateWindow failed\n"); return 1; }

    // ---- Debug layer (before creating the device) ----
    UINT factory_flags = 0;
#ifdef DEBUG_BUILD
    {
        ID3D12Debug *debug = nullptr;
        if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug))))
        {
            debug->EnableDebugLayer();
            debug->Release();
            factory_flags |= DXGI_CREATE_FACTORY_DEBUG;
        }
    }
#endif

    // ---- Factory, adapter, device ----
    IDXGIFactory4 *factory = nullptr;
    CHECK(CreateDXGIFactory2(factory_flags, IID_PPV_ARGS(&factory)));

    IDXGIAdapter1 *adapter = nullptr;
    for (UINT i = 0; factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; i++)
    {
        DXGI_ADAPTER_DESC1 desc;
        adapter->GetDesc1(&desc);
        if (!(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) &&
            SUCCEEDED(D3D12CreateDevice(adapter, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), nullptr)))
            break;                                // this adapter can do DX12
        adapter->Release();
        adapter = nullptr;
    }
    if (!adapter) { printf("No DX12-capable GPU found\n"); return 1; }
    CHECK(D3D12CreateDevice(adapter, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&g_device)));
    adapter->Release();

    // ---- Command queue ----
    D3D12_COMMAND_QUEUE_DESC qd = {};
    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    CHECK(g_device->CreateCommandQueue(&qd, IID_PPV_ARGS(&g_queue)));

    // ---- Swapchain ----
    DXGI_SWAP_CHAIN_DESC1 sd = {};
    sd.Width            = g_width;
    sd.Height           = g_height;
    sd.Format           = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.SampleDesc.Count = 1;
    sd.BufferUsage      = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount      = FRAME_COUNT;
    sd.SwapEffect       = DXGI_SWAP_EFFECT_FLIP_DISCARD;

    IDXGISwapChain1 *sc1 = nullptr;
    CHECK(factory->CreateSwapChainForHwnd(g_queue, hwnd, &sd, nullptr, nullptr, &sc1));
    CHECK(sc1->QueryInterface(IID_PPV_ARGS(&g_swapchain)));
    sc1->Release();
    factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);
    factory->Release();

    // ---- RTV descriptor heap + render targets ----
    D3D12_DESCRIPTOR_HEAP_DESC hd = {};
    hd.NumDescriptors = FRAME_COUNT;
    hd.Type           = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    CHECK(g_device->CreateDescriptorHeap(&hd, IID_PPV_ARGS(&g_rtv_heap)));
    g_rtv_size = g_device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    create_render_targets();

    // ---- Command allocator and list ----
    CHECK(g_device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&g_allocator)));

    // ---- Root signature (empty: no resources bound) ----
    D3D12_ROOT_SIGNATURE_DESC rsd = {};
    rsd.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;
    ID3DBlob *rs_blob = nullptr, *rs_err = nullptr;
    CHECK(D3D12SerializeRootSignature(&rsd, D3D_ROOT_SIGNATURE_VERSION_1, &rs_blob, &rs_err));
    ID3D12RootSignature *root_sig = nullptr;
    CHECK(g_device->CreateRootSignature(0, rs_blob->GetBufferPointer(), rs_blob->GetBufferSize(),
                                        IID_PPV_ARGS(&root_sig)));
    rs_blob->Release();
    SAFE_RELEASE(rs_err);

    // ---- Shaders + pipeline state ----
    ID3DBlob *vs = compile("vs_main", "vs_5_0");
    ID3DBlob *ps = compile("ps_main", "ps_5_0");

    D3D12_INPUT_ELEMENT_DESC layout[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,    0, 0,  D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
        {"COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
    };

    D3D12_GRAPHICS_PIPELINE_STATE_DESC pso = {};
    pso.pRootSignature = root_sig;
    pso.VS = {vs->GetBufferPointer(), vs->GetBufferSize()};
    pso.PS = {ps->GetBufferPointer(), ps->GetBufferSize()};
    pso.InputLayout = {layout, 2};

    pso.RasterizerState.FillMode        = D3D12_FILL_MODE_SOLID;
    pso.RasterizerState.CullMode        = D3D12_CULL_MODE_NONE;
    pso.RasterizerState.DepthClipEnable = TRUE;

    auto &rt = pso.BlendState.RenderTarget[0];
    rt.SrcBlend             = D3D12_BLEND_ONE;
    rt.DestBlend            = D3D12_BLEND_ZERO;
    rt.BlendOp              = D3D12_BLEND_OP_ADD;
    rt.SrcBlendAlpha        = D3D12_BLEND_ONE;
    rt.DestBlendAlpha       = D3D12_BLEND_ZERO;
    rt.BlendOpAlpha         = D3D12_BLEND_OP_ADD;
    rt.LogicOp              = D3D12_LOGIC_OP_NOOP;
    rt.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;

    pso.DepthStencilState.DepthEnable   = FALSE;
    pso.DepthStencilState.StencilEnable = FALSE;
    pso.SampleMask                      = UINT_MAX;
    pso.PrimitiveTopologyType           = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    pso.NumRenderTargets                = 1;
    pso.RTVFormats[0]                   = DXGI_FORMAT_R8G8B8A8_UNORM;
    pso.SampleDesc.Count                = 1;

    ID3D12PipelineState *pipeline = nullptr;
    CHECK(g_device->CreateGraphicsPipelineState(&pso, IID_PPV_ARGS(&pipeline)));
    vs->Release();
    ps->Release();

    // ---- Command list (created open, so close it; we Reset it each frame) ----
    CHECK(g_device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, g_allocator, pipeline,
                                      IID_PPV_ARGS(&g_list)));
    CHECK(g_list->Close());

    // ---- Vertex buffer (upload heap: simple, fine for a tiny static mesh) ----
    Vertex verts[] = {
        { 0.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f, 1.0f},
        { 0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f, 1.0f},
        {-0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f, 1.0f},
    };

    D3D12_HEAP_PROPERTIES heap = {};
    heap.Type = D3D12_HEAP_TYPE_UPLOAD;

    D3D12_RESOURCE_DESC rd = {};
    rd.Dimension          = D3D12_RESOURCE_DIMENSION_BUFFER;
    rd.Width              = sizeof(verts);
    rd.Height             = 1;
    rd.DepthOrArraySize   = 1;
    rd.MipLevels          = 1;
    rd.Format             = DXGI_FORMAT_UNKNOWN;
    rd.SampleDesc.Count   = 1;
    rd.Layout             = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

    ID3D12Resource *vbuf = nullptr;
    CHECK(g_device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &rd,
                                            D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
                                            IID_PPV_ARGS(&vbuf)));
    void *mapped = nullptr;
    D3D12_RANGE no_read = {0, 0};                 // we won't read it on the CPU
    CHECK(vbuf->Map(0, &no_read, &mapped));
    memcpy(mapped, verts, sizeof(verts));
    vbuf->Unmap(0, nullptr);

    D3D12_VERTEX_BUFFER_VIEW vbv = {};
    vbv.BufferLocation = vbuf->GetGPUVirtualAddress();
    vbv.SizeInBytes    = sizeof(verts);
    vbv.StrideInBytes  = sizeof(Vertex);

    // ---- Fence ----
    CHECK(g_device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&g_fence)));
    g_fence_event = CreateEventA(nullptr, FALSE, FALSE, nullptr);

    ShowWindow(hwnd, SW_SHOW);

    // ---- Main loop ----
    bool running = true;
    while (running)
    {
        MSG msg;
        while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT) running = false;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        if (!running) break;

        UINT frame = g_swapchain->GetCurrentBackBufferIndex();

        // Safe to reset because we wait for the GPU at the end of every frame.
        CHECK(g_allocator->Reset());
        CHECK(g_list->Reset(g_allocator, pipeline));

        g_list->SetGraphicsRootSignature(root_sig);

        D3D12_VIEWPORT vp = {0.0f, 0.0f, (float)g_width, (float)g_height, 0.0f, 1.0f};
        D3D12_RECT scissor = {0, 0, (LONG)g_width, (LONG)g_height};
        g_list->RSSetViewports(1, &vp);
        g_list->RSSetScissorRects(1, &scissor);

        D3D12_RESOURCE_BARRIER to_rt = transition(g_targets[frame],
            D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
        g_list->ResourceBarrier(1, &to_rt);

        D3D12_CPU_DESCRIPTOR_HANDLE rtv = g_rtv_heap->GetCPUDescriptorHandleForHeapStart();
        rtv.ptr += (SIZE_T)frame * g_rtv_size;
        g_list->OMSetRenderTargets(1, &rtv, FALSE, nullptr);

        const float clear[4] = {0.1f, 0.1f, 0.12f, 1.0f};
        g_list->ClearRenderTargetView(rtv, clear, 0, nullptr);

        g_list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        g_list->IASetVertexBuffers(0, 1, &vbv);
        g_list->DrawInstanced(3, 1, 0, 0);

        D3D12_RESOURCE_BARRIER to_present = transition(g_targets[frame],
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
        g_list->ResourceBarrier(1, &to_present);

        CHECK(g_list->Close());
        ID3D12CommandList *lists[] = {g_list};
        g_queue->ExecuteCommandLists(1, lists);

        CHECK(g_swapchain->Present(1, 0));
        wait_for_gpu();
    }

    // ---- Cleanup (GPU must be idle first) ----
    wait_for_gpu();
    CloseHandle(g_fence_event);
    SAFE_RELEASE(vbuf);
    SAFE_RELEASE(g_fence);
    SAFE_RELEASE(g_list);
    SAFE_RELEASE(pipeline);
    SAFE_RELEASE(root_sig);
    SAFE_RELEASE(g_allocator);
    for (UINT i = 0; i < FRAME_COUNT; i++) SAFE_RELEASE(g_targets[i]);
    SAFE_RELEASE(g_rtv_heap);
    SAFE_RELEASE(g_swapchain);
    SAFE_RELEASE(g_queue);
    SAFE_RELEASE(g_device);
    DestroyWindow(hwnd);
    return 0;


}



#endif //DX12_TYPES_H
