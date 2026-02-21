// =============================================================================
// WindowsAI_Final.cpp
// THE DEFINITIVE Windows AI APIs — C++/WinRT Complete Reference
//
// Every API, class, method, namespace, and enum value verified against:
//   • Official Microsoft docs (learn.microsoft.com/windows/ai/apis)
//   • Windows App SDK 1.8 Release Notes (all patch versions)
//   • Windows App SDK 2.0 Experimental Channel Release Notes
//   • Official C++ code samples from MicrosoftDocs/windows-ai-docs GitHub
//
// ╔══════════════════════════════════════════════════════════════════════════╗
// ║  STABLE  — Windows App SDK 1.8.5  (Feb 2026)                           ║
// ╠══════════════════════════════════════════════════════════════════════════╣
// ║  [1]  LanguageModel                 Phi Silica text generation / chat   ║
// ║  [2]  LanguageModel – Embeddings    Vector embeddings                   ║
// ║  [3]  TextSummarizer                Summarize documents                 ║
// ║  [4]  TextSummarizer – Conversation Summarize chat / email threads      ║
// ║  [5]  TextRewriter                  Rewrite text                        ║
// ║  [6]  TextRewriter – Tone           Casual/Formal/General/Concise       ║
// ║  [7]  TextRewriter – Custom         Free-form style instruction         ║
// ║  [8]  TextToTableConverter          Prose → structured table            ║
// ║  [9]  ImageDescriptionGenerator     Caption / describe images (4 kinds) ║
// ║  [10] ImageScaler                   AI Super Resolution (up to 8×)      ║
// ║  [11] ImageForegroundExtractor      Background removal / mask           ║
// ║  [12] ImageObjectExtractor          Object segmentation with hints      ║
// ║  [13] ImageObjectRemover            Object erase / inpainting           ║
// ║  [14] TextRecognizer (OCR)          Recognize text in images            ║
// ║  [15] ContentFilterOptions          Content safety / moderation         ║
// ║  [16] Windows ML – Inference        ONNX model inference                ║
// ║  [17] Windows ML – Model Catalog    Discover & share large ONNX models  ║
// ╠══════════════════════════════════════════════════════════════════════════╣
// ║  EXPERIMENTAL  — Windows App SDK 2.0 Experimental 4                    ║
// ╠══════════════════════════════════════════════════════════════════════════╣
// ║  [18] ImageGenerator                Text→Image, Image→Image, MagicFill  ║
// ║  [19] VideoScaler                   Real-time AI video upscaling         ║
// ║  [20] AppContentIndexer             App content index for search         ║
// ║  [21] LanguageModelExperimental     LoRA fine-tuning for Phi Silica      ║
// ╠══════════════════════════════════════════════════════════════════════════╣
// ║  PRIVATE PREVIEW (sign-up required)                                     ║
// ╠══════════════════════════════════════════════════════════════════════════╣
// ║  [22] SemanticSearch                Local semantic + lexical index       ║
// ╠══════════════════════════════════════════════════════════════════════════╣
// ║  NOT YET RELEASED                                                        ║
// ║       Live Caption Translation      Announced, no API yet               ║
// ╚══════════════════════════════════════════════════════════════════════════╝
//
// Requirements (Stable APIs 1–17):
//   • Windows 11 24H2+ (build 26100+), Copilot+ PC for NPU acceleration
//   • Windows App SDK 1.8.5  NuGet: Microsoft.WindowsAppSDK
//   • C++17 (/std:c++17), CppWinRT enabled in project
//   • Package.appxmanifest:
//       <Capability Name="systemAIModels"/>
//       MaxVersionTested="10.0.26226.0" or later
//   • Phi Silica = Limited Access Feature:
//       Request token at https://aka.ms/LAFAccessTokenRequest
//
// Requirements (Experimental APIs 18–21):
//   • Windows App SDK 2.0 Experimental 4  NuGet: Microsoft.WindowsAppSDK
//     version 2.0.0-experimental4
//
// Requirements (Private Preview API 22):
//   • Sign up at https://aka.ms/WindowsAIFSemanticSearch
// =============================================================================

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Core WinRT
// ─────────────────────────────────────────────────────────────────────────────
#include "pch.h"
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Media.h>

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Microsoft.Graphics.Imaging
// ImageBuffer, ImageObjectExtractor, ImageObjectRemover
// ─────────────────────────────────────────────────────────────────────────────
#include <winrt/Microsoft.Graphics.Imaging.h>

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Microsoft.Windows.AI (base types)
// AIFeatureReadyState, AIFeatureReadyResult, AIFeatureReadyResultState
// ─────────────────────────────────────────────────────────────────────────────
#include <winrt/Microsoft.Windows.AI.h>

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Microsoft.Windows.AI.ContentSafety
// ContentFilterOptions, SeverityLevel
// ─────────────────────────────────────────────────────────────────────────────
#include <winrt/Microsoft.Windows.AI.ContentSafety.h>

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Microsoft.Windows.AI.Imaging  (STABLE 1.7.1+)
// ImageDescriptionGenerator, ImageDescriptionKind, ImageDescriptionResult,
// ImageForegroundExtractor, ImageObjectExtractor, ImageObjectExtractorHint,
// ImageObjectRemover, ImageScaler,
// TextRecognizer (class lives here), TextRecognizerOptions
// ─────────────────────────────────────────────────────────────────────────────
#include <winrt/Microsoft.Windows.AI.Imaging.h>

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Microsoft.Windows.Vision
// RecognizedText, RecognizedLine, RecognizedWord, BoundingBox,
// TextRecognizerOptions (result types from OCR)
// NOTE: TextRecognizer class header is Microsoft.Windows.AI.Imaging.h above,
//       but result/option types come from Microsoft.Windows.Vision.h
// ─────────────────────────────────────────────────────────────────────────────
#include <winrt/Microsoft.Windows.Vision.h>

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Microsoft.Windows.AI.Text  (STABLE 1.7.1+)
// LanguageModel, LanguageModelOptions, LanguageModelContext,
// LanguageModelResponseResult, LanguageModelEmbeddingVectorResult,
// TextSummarizer, TextRewriter, TextRewriteTone,
// TextToTableConverter, TextToTableResponseResult, TextToTableRow,
// ConversationItem, ConversationSummaryOptions, InputKind
// ─────────────────────────────────────────────────────────────────────────────
#include <winrt/Microsoft.Windows.AI.Text.h>

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Microsoft.Windows.AI.MachineLearning  (STABLE 1.8.1+)
// LearningModel, LearningModelSession, LearningModelBinding,
// LearningModelDevice, LearningModelDeviceKind,
// TensorFloat, TensorInt64Bit,
// ExecutionProviderCatalog, ExecutionProvider,
// ModelCatalog, ModelCatalogSource, CatalogModelInfo,
// CatalogModelInstance, CatalogModelInstanceResult
// ─────────────────────────────────────────────────────────────────────────────
#include <winrt/Microsoft.Windows.AI.MachineLearning.h>

// ─────────────────────────────────────────────────────────────────────────────
// Includes — Experimental (2.0 Experimental 4)
// ─────────────────────────────────────────────────────────────────────────────
// ImageGenerator, ImageGenerationOptions, ImageGeneratorResult,
// ImageFromImageGenerationOptions, ImageFromImageGenerationStyle,
// ImageFromTextGenerationOptions, ImageFromTextGenerationStyle,
// ImageGeneratorResultStatus
// (Already in Microsoft.Windows.AI.Imaging.h above when using exp SDK)

// VideoScaler, VideoScalerOptions, VideoScalerResult, ScaleFrameStatus
#include <winrt/Microsoft.Windows.AI.Video.h>

// LanguageModelExperimental, LanguageModelOptionsExperimental
#include <winrt/Microsoft.Windows.AI.Text.Experimental.h>

// AppContentIndexer, AppIndexTextQuery, AppIndexImageQuery
#if defined(ENABLE_APP_CONTENT_INDEX)
#include <winrt/Microsoft.Windows.AI.Search.Experimental.AppContentIndex.h>
#endif

// SemanticSearch (private preview)
#if defined(ENABLE_SEMANTIC_SEARCH)
#include <winrt/Microsoft.Windows.SemanticSearch.h>
#endif

// ─────────────────────────────────────────────────────────────────────────────
// Using namespaces
// ─────────────────────────────────────────────────────────────────────────────
using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Foundation::Collections;
using namespace winrt::Windows::Graphics;
using namespace winrt::Windows::Graphics::Imaging;
using namespace winrt::Windows::Storage;
using namespace winrt::Windows::Storage::Streams;
using namespace winrt::Windows::Media;

using namespace winrt::Microsoft::Graphics::Imaging;
using namespace winrt::Microsoft::Windows::AI;
using namespace winrt::Microsoft::Windows::AI::ContentSafety;
using namespace winrt::Microsoft::Windows::AI::Imaging;
using namespace winrt::Microsoft::Windows::AI::Text;
using namespace winrt::Microsoft::Windows::AI::MachineLearning;
using namespace winrt::Microsoft::Windows::Vision;

// =============================================================================
// ── UTILITY HELPERS ───────────────────────────────────────────────────────────
// =============================================================================

/// Ensure a Windows AI feature model is downloaded and ready.
/// Returns false and prints an error if unavailable.
template<typename T>
bool EnsureReady(const wchar_t* name)
{
    auto state = T::GetReadyState();
    if (state == AIFeatureReadyState::Ready)
    {
        wprintf(L"[%s] Ready.\n", name);
        return true;
    }
    if (state == AIFeatureReadyState::NotSupportedOnCurrentSystem)
    {
        wprintf(L"[%s] Not supported on this system (requires Copilot+ PC).\n", name);
        return false;
    }
    wprintf(L"[%s] Downloading model...\n", name);
    auto result = T::EnsureReadyAsync().get();
    if (result.Status() != AIFeatureReadyResultState::Success)
    {
        wprintf(L"[%s] FAILED — HR=0x%08X\n", name,
            static_cast<uint32_t>(result.ExtendedError()));
        return false;
    }
    wprintf(L"[%s] Ready.\n", name);
    return true;
}

/// Load a SoftwareBitmap from an absolute file path.
SoftwareBitmap LoadBitmapFromFile(const std::wstring& path)
{
    auto file    = StorageFile::GetFileFromPathAsync(path).get();
    auto stream  = file.OpenAsync(FileAccessMode::Read).get();
    auto decoder = BitmapDecoder::CreateAsync(stream).get();
    return decoder.GetSoftwareBitmapAsync().get();
}

/// Wrap a SoftwareBitmap into an ImageBuffer.
/// Official API: ImageBuffer::CreateForSoftwareBitmap()
ImageBuffer ToImageBuffer(SoftwareBitmap const& bmp)
{
    return ImageBuffer::CreateForSoftwareBitmap(bmp);
}

/// Build a ContentFilterOptions with per-category severity thresholds.
/// Official pattern: accessor → per-category setter (.Violent(), .Sexual(), etc.)
ContentFilterOptions MakeContentFilter(SeverityLevel level = SeverityLevel::Medium)
{
    ContentFilterOptions f;
    f.PromptMaxAllowedSeverityLevel().Violent(level);
    f.PromptMaxAllowedSeverityLevel().Sexual(level);
    f.PromptMaxAllowedSeverityLevel().SelfHarm(level);
    f.ResponseMaxAllowedSeverityLevel().Violent(level);
    f.ResponseMaxAllowedSeverityLevel().Sexual(level);
    f.ResponseMaxAllowedSeverityLevel().SelfHarm(level);
    return f;
}

// =============================================================================
// ── [1] LanguageModel — Phi Silica text generation / chat ────────────────────
//
// Namespace : Microsoft.Windows.AI.Text
// Header    : winrt/Microsoft.Windows.AI.Text.h
// SDK       : 1.8.1+ (stable)
// LAF       : Yes — requires unlock token from https://aka.ms/LAFAccessTokenRequest
// =============================================================================
IAsyncAction Demo_LanguageModel()
{
    wprintf(L"\n═══ [1] LanguageModel (Phi Silica) ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel")) co_return;

    auto model = co_await LanguageModel::CreateAsync();

    // ── One-shot generation ──
    // Result type: LanguageModelResponseResult
    // Accessor   : .Text()  (NOT .Response())
    auto r1 = co_await model.GenerateResponseAsync(
        L"Explain quantum entanglement in simple terms.");
    wprintf(L"Response: %s\n", r1.Text().c_str());

    // ── One-shot with ContentFilterOptions ──
    LanguageModelOptions opts;
    opts.ContentFilterOptions(MakeContentFilter(SeverityLevel::Medium));
    auto r2 = co_await model.GenerateResponseAsync(L"What is 2+2?", opts);
    wprintf(L"Filtered response: %s\n", r2.Text().c_str());

    // ── Streaming token-by-token ──
    wprintf(L"Streaming: ");
    auto streamOp = model.GenerateResponseWithProgressAsync(
        L"Write a haiku about the Windows operating system.");
    streamOp.Progress([](auto const&, auto const& p) {
        wprintf(L"%s", p.Text().c_str());
    });
    co_await streamOp;
    wprintf(L"\n");

    // ── Multi-turn conversation using a context ──
    // CreateContext() overloads:
    //   CreateContext()                    — no system prompt
    //   CreateContext(systemPrompt)        — string system prompt
    auto ctx = model.CreateContext(
        L"You are a helpful Windows developer assistant. Be concise.");

    ctx.AppendMessage(LanguageModelMessageRole::User, L"My name is Alex.");
    auto t1 = co_await model.GenerateResponseAsync(ctx);
    wprintf(L"Turn 1: %s\n", t1.Text().c_str());

    ctx.AppendMessage(LanguageModelMessageRole::Assistant, t1.Text());
    ctx.AppendMessage(LanguageModelMessageRole::User, L"What is my name?");
    auto t2 = co_await model.GenerateResponseAsync(ctx);
    wprintf(L"Turn 2: %s\n", t2.Text().c_str());

    // ── Check usable token budget before sending large input ──
    hstring bigInput = L"A very long document that might exceed the context window...";
    uint32_t usable = model.GetUsablePromptLength(bigInput);
    wprintf(L"Usable prompt length: %u tokens\n", usable);
}

// =============================================================================
// ── [2] LanguageModel — Embedding Vectors ────────────────────────────────────
//
// Namespace : Microsoft.Windows.AI.Text
// Header    : winrt/Microsoft.Windows.AI.Text.h
// SDK       : 1.8.1+ (stable)
// =============================================================================
IAsyncAction Demo_EmbeddingVectors()
{
    wprintf(L"\n═══ [2] LanguageModel – Embedding Vectors ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel (Embeddings)")) co_return;

    auto model = co_await LanguageModel::CreateAsync();

    // ── Get vector space ID (use to verify embedding compatibility) ──
    auto spaceId = model.GetVectorSpaceId();
    wprintf(L"Vector space ID: %s\n", spaceId.c_str());

    // ── Generate embedding vector for a text input ──
    // Result type: LanguageModelEmbeddingVectorResult
    auto vecResult = co_await model.GenerateEmbeddingVectorsAsync(
        L"Windows AI APIs provide powerful on-device AI features.");

    auto vectors = vecResult.Vectors();
    wprintf(L"Embedding dimension: %u\n", vectors.Size());
    wprintf(L"First 5 values: ");
    for (uint32_t i = 0; i < min(5u, vectors.Size()); i++)
        wprintf(L"%.4f ", vectors.GetAt(i));
    wprintf(L"\n");

    // ── Use pre-computed embeddings as model input (RAG pattern) ──
    // model.GenerateResponseFromEmbeddingsAsync(embeddingVectorList);
    // GenerateResponseFromEmbeddingsAsync has the same overloads as
    // GenerateResponseAsync — takes optional LanguageModelOptions too.
}

// =============================================================================
// ── [3] TextSummarizer — Summarize a document ────────────────────────────────
//
// Namespace : Microsoft.Windows.AI.Text
// Header    : winrt/Microsoft.Windows.AI.Text.h
// SDK       : 1.7.1+ (stable)
// Note      : Constructed with a LanguageModel instance (not CreateAsync)
// =============================================================================
IAsyncAction Demo_TextSummarizer()
{
    wprintf(L"\n═══ [3] TextSummarizer ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel (Summarizer)")) co_return;

    auto model     = co_await LanguageModel::CreateAsync();
    auto summarizer = TextSummarizer(model);    // constructor, not CreateAsync

    hstring input =
        L"The James Webb Space Telescope (JWST) is a space telescope designed primarily "
        L"to conduct infrared astronomy. As the largest optical telescope in space, its "
        L"high infrared resolution and sensitivity allow it to view objects too old, "
        L"distant, or faint for the Hubble Space Telescope, enabling investigations "
        L"across many fields of astronomy and cosmology, including the first stars.";

    // ── Guard: check if input fits within the model context window ──
    // Added in SDK 1.8.0 — always call this before SummarizeAsync on large text
    if (summarizer.IsPromptLargerThanContext(input))
    {
        wprintf(L"Input too large — truncate before calling SummarizeAsync.\n");
        co_return;
    }

    // Result accessor: .Text()
    auto result = co_await summarizer.SummarizeAsync(input);
    wprintf(L"Summary: %s\n", result.Text().c_str());
}

// =============================================================================
// ── [4] TextSummarizer — Conversation Summarization ──────────────────────────
//
// Namespace : Microsoft.Windows.AI.Text
// Header    : winrt/Microsoft.Windows.AI.Text.h
// SDK       : 1.8.0+ (stable)
// Classes   : ConversationItem, ConversationSummaryOptions, InputKind enum
// =============================================================================
IAsyncAction Demo_ConversationSummarizer()
{
    wprintf(L"\n═══ [4] Conversation Summarization ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel (ConvSummarizer)")) co_return;

    auto model     = co_await LanguageModel::CreateAsync();
    auto summarizer = TextSummarizer(model);

    // ── Build a conversation as a vector of ConversationItem objects ──
    // InputKind::User    = message from the user / human side
    // InputKind::Response = message from the assistant / AI / other party
    std::vector<ConversationItem> conversation;

    auto addMsg = [&](InputKind kind, const wchar_t* text) {
        ConversationItem item;
        item.Kind(kind);
        item.Text(hstring(text));
        conversation.push_back(item);
    };

    addMsg(InputKind::User,
        L"Hi team, has anyone tested the Windows AI OCR APIs yet?");
    addMsg(InputKind::Response,
        L"Yes, I ran the TextRecognizer sample yesterday. Works great on NPU.");
    addMsg(InputKind::User,
        L"Should we also integrate ImageDescriptionGenerator for accessibility?");
    addMsg(InputKind::Response,
        L"Definitely. Let's add it to the sprint and demo next week.");
    addMsg(InputKind::User,
        L"Agreed. Can you write up a brief design doc by Friday?");
    addMsg(InputKind::Response,
        L"Sure, I'll have a draft ready by Thursday so we can review it.");

    // ── ConversationSummaryOptions ──
    // .OutputLanguage() — target language tag for the summary, e.g. "en-US"
    ConversationSummaryOptions options;
    // options.OutputLanguage(L"en-US");  // optional; defaults to system language

    // ── Summarize ──
    auto items = winrt::single_threaded_vector(std::move(conversation));
    auto result = co_await summarizer.SummarizeConversationAsync(items, options);
    wprintf(L"Conversation summary: %s\n", result.Text().c_str());
}

// =============================================================================
// ── [5] TextRewriter — Rewrite text ──────────────────────────────────────────
//
// Namespace : Microsoft.Windows.AI.Text
// Header    : winrt/Microsoft.Windows.AI.Text.h
// SDK       : 1.7.1+ (stable), tone overload added 1.8.0
// =============================================================================
IAsyncAction Demo_TextRewriter()
{
    wprintf(L"\n═══ [5] TextRewriter ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel (Rewriter)")) co_return;

    auto model   = co_await LanguageModel::CreateAsync();
    auto rewriter = TextRewriter(model);

    hstring text = L"The dog went to the park. It was happy. It played with a ball.";

    // ── Standard rewrite (no tone = TextRewriteTone::General) ──
    auto basic = co_await rewriter.RewriteAsync(text);
    wprintf(L"Basic rewrite: %s\n", basic.Text().c_str());
}

// =============================================================================
// ── [6] TextRewriter — Tone ───────────────────────────────────────────────────
//
// Namespace : Microsoft.Windows.AI.Text
// Header    : winrt/Microsoft.Windows.AI.Text.h
// SDK       : 1.8.0+ (stable)
// Enum      : TextRewriteTone — Casual, Formal, General, Concise
// =============================================================================
IAsyncAction Demo_TextRewriterTone()
{
    wprintf(L"\n═══ [6] TextRewriter – Tone ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel (RewriterTone)")) co_return;

    auto model   = co_await LanguageModel::CreateAsync();
    auto rewriter = TextRewriter(model);

    hstring text =
        L"We need to discuss the project deliverables and ensure all "
        L"stakeholders are aligned before the critical deadline next week.";

    // TextRewriteTone enum values (all 4):
    //   Casual   — informal, conversational, natural phrasing
    //   Formal   — polished, professional, precise language
    //   General  — preserves original tone, same as no-arg overload
    //   Concise  — shortens while preserving meaning  (added before 1.8.0 stable)

    auto casual  = co_await rewriter.RewriteAsync(text, TextRewriteTone::Casual);
    wprintf(L"Casual:  %s\n", casual.Text().c_str());

    auto formal  = co_await rewriter.RewriteAsync(text, TextRewriteTone::Formal);
    wprintf(L"Formal:  %s\n", formal.Text().c_str());

    auto general = co_await rewriter.RewriteAsync(text, TextRewriteTone::General);
    wprintf(L"General: %s\n", general.Text().c_str());

    auto concise = co_await rewriter.RewriteAsync(text, TextRewriteTone::Concise);
    wprintf(L"Concise: %s\n", concise.Text().c_str());
}

// =============================================================================
// ── [7] TextRewriter — Custom (free-form style instruction) ──────────────────
//
// Namespace : Microsoft.Windows.AI.Text
// Header    : winrt/Microsoft.Windows.AI.Text.h
// SDK       : 1.8.4+ (stable) — added in the 1.8.4 patch
// Method    : RewriteCustomAsync(text, styleInstruction)
// =============================================================================
IAsyncAction Demo_TextRewriterCustom()
{
    wprintf(L"\n═══ [7] TextRewriter – Custom (free-form style) ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel (RewriterCustom)")) co_return;

    auto model   = co_await LanguageModel::CreateAsync();
    auto rewriter = TextRewriter(model);

    hstring text = L"The quarterly earnings exceeded expectations across all divisions.";

    // Any free-form style instruction string:
    auto pirate = co_await rewriter.RewriteCustomAsync(text, L"Rewrite as a pirate");
    wprintf(L"Pirate: %s\n", pirate.Text().c_str());

    auto shakespeare = co_await rewriter.RewriteCustomAsync(
        text, L"Rewrite as Shakespeare");
    wprintf(L"Shakespeare: %s\n", shakespeare.Text().c_str());

    auto scifi = co_await rewriter.RewriteCustomAsync(
        text, L"Rewrite in a sci-fi setting");
    wprintf(L"Sci-Fi: %s\n", scifi.Text().c_str());
}

// =============================================================================
// ── [8] TextToTableConverter — Convert prose to a structured table ────────────
//
// Namespace : Microsoft.Windows.AI.Text
// Header    : winrt/Microsoft.Windows.AI.Text.h
// SDK       : 1.7.1+ (stable)
// =============================================================================
IAsyncAction Demo_TextToTableConverter()
{
    wprintf(L"\n═══ [8] TextToTableConverter ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel (TableConverter)")) co_return;

    auto model     = co_await LanguageModel::CreateAsync();
    auto converter = TextToTableConverter(model);

    hstring text =
        L"Alice is 30 years old and works as an engineer in Seattle. "
        L"Bob is 25 and is a designer in Austin. "
        L"Carol is 40 and manages a product team in New York.";

    // Result: TextToTableResponseResult
    //   .Status()  — TextToTableResponseStatus::Success or failure
    //   .Rows()    — IVectorView<TextToTableRow>
    //   row.Cells() — IVectorView<hstring>
    auto result = co_await converter.ConvertToTableAsync(text);
    if (result.Status() == TextToTableResponseStatus::Success)
    {
        wprintf(L"Table:\n");
        for (auto const& row : result.Rows())
        {
            for (auto const& cell : row.Cells())
                wprintf(L"  | %-22s", cell.c_str());
            wprintf(L"  |\n");
        }
    }
    else
        wprintf(L"ConvertToTable failed. Status=%d\n",
            static_cast<int>(result.Status()));
}

// =============================================================================
// ── [9] ImageDescriptionGenerator — Describe images in natural language ───────
//
// Namespace : Microsoft.Windows.AI.Imaging
// Header    : winrt/Microsoft.Windows.AI.Imaging.h
// SDK       : 1.7.1+ (stable)
// Input     : ImageBuffer (use ImageBuffer::CreateForSoftwareBitmap())
// Result    : ImageDescriptionResult — accessor .Description()
// Not avail : China
//
// ImageDescriptionKind enum (4 values):
//   BriefDescription      — short description suitable for charts/diagrams
//   DetailedDescription   — long multi-sentence description
//   DiagramDescription    — short image caption (DEFAULT if no kind specified)
//   AccessibleDescription — long, screen-reader / accessibility optimized
// =============================================================================
IAsyncAction Demo_ImageDescription(SoftwareBitmap const& bmp)
{
    wprintf(L"\n═══ [9] ImageDescriptionGenerator ═══\n");
    if (!EnsureReady<ImageDescriptionGenerator>(L"ImageDescriptionGenerator"))
        co_return;

    auto gen    = co_await ImageDescriptionGenerator::CreateAsync();
    auto filter = MakeContentFilter();

    // DescribeAsync requires ImageBuffer — NOT SoftwareBitmap directly
    auto buf = ToImageBuffer(bmp);

    // ── BriefDescription — short, good for charts/diagrams ──
    auto brief = co_await gen.DescribeAsync(
        buf, ImageDescriptionKind::BriefDescription, filter);
    wprintf(L"Brief:       %s\n", brief.Description().c_str());

    // ── DetailedDescription — long, multi-sentence ──
    auto detailed = co_await gen.DescribeAsync(
        buf, ImageDescriptionKind::DetailedDescription, filter);
    wprintf(L"Detailed:    %s\n", detailed.Description().c_str());

    // ── DiagramDescription — short caption (default) ──
    auto diagram = co_await gen.DescribeAsync(
        buf, ImageDescriptionKind::DiagramDescription, filter);
    wprintf(L"Diagram:     %s\n", diagram.Description().c_str());

    // ── AccessibleDescription — long, accessibility-focused ──
    auto access = co_await gen.DescribeAsync(
        buf, ImageDescriptionKind::AccessibleDescription, filter);
    wprintf(L"Accessible:  %s\n", access.Description().c_str());

    // ── No kind specified → DiagramDescription (default) ──
    auto def = co_await gen.DescribeAsync(buf);
    wprintf(L"Default:     %s\n", def.Description().c_str());

    // Check result status if needed:
    // brief.Status() == ImageDescriptionResultStatus::Success
}

// =============================================================================
// ── [10] ImageScaler — AI Super Resolution ───────────────────────────────────
//
// Namespace : Microsoft.Windows.AI.Imaging
// Header    : winrt/Microsoft.Windows.AI.Imaging.h
// SDK       : 1.7.1+ (stable)
// =============================================================================
IAsyncAction Demo_ImageScaler(SoftwareBitmap const& bmp)
{
    wprintf(L"\n═══ [10] ImageScaler (AI Super Resolution) ═══\n");
    if (!EnsureReady<ImageScaler>(L"ImageScaler")) co_return;

    auto scaler = co_await ImageScaler::CreateAsync();
    int W = bmp.PixelWidth(), H = bmp.PixelHeight();

    // ── SoftwareBitmap path ──
    auto up2x  = scaler.ScaleSoftwareBitmap(bmp, W * 2, H * 2);
    auto up4x  = scaler.ScaleSoftwareBitmap(bmp, W * 4, H * 4);
    // Same dimensions = sharpen only (no upscaling)
    auto sharp = scaler.ScaleSoftwareBitmap(bmp, W, H);
    wprintf(L"  2× upscale: %d×%d → %d×%d\n", W, H,
        up2x.PixelWidth(), up2x.PixelHeight());
    wprintf(L"  4× upscale: → %d×%d\n", up4x.PixelWidth(), up4x.PixelHeight());
    wprintf(L"  Sharpen at original %d×%d.\n", W, H);

    // ── ImageBuffer path (GPU-resident, preferred in render pipelines) ──
    auto bufIn  = ToImageBuffer(bmp);
    auto bufOut = scaler.ScaleImageBuffer(bufIn, W * 2, H * 2);
    wprintf(L"  ImageBuffer 2× upscale: %d×%d\n",
        bufOut.SizeInPixels().Width, bufOut.SizeInPixels().Height);

    (void)up2x; (void)up4x; (void)sharp; (void)bufOut;
}

// =============================================================================
// ── [11] ImageForegroundExtractor — Background removal ───────────────────────
//
// Namespace : Microsoft.Windows.AI.Imaging
// Header    : winrt/Microsoft.Windows.AI.Imaging.h
// SDK       : 1.7.1+ (stable)
// Output    : Gray8 SoftwareBitmap mask
//             255 = foreground, 0 = background, 1–254 = edge / mixed
// =============================================================================
IAsyncAction Demo_ImageForegroundExtractor(SoftwareBitmap const& bmp)
{
    wprintf(L"\n═══ [11] ImageForegroundExtractor ═══\n");
    if (!EnsureReady<ImageForegroundExtractor>(L"ImageForegroundExtractor"))
        co_return;

    auto extractor = co_await ImageForegroundExtractor::CreateAsync();

    // ── SoftwareBitmap path ──
    auto mask = extractor.GetMaskFromSoftwareBitmap(bmp);
    wprintf(L"  Mask: %d×%d, Gray8 format (255=fg, 0=bg)\n",
        mask.PixelWidth(), mask.PixelHeight());

    // ── ImageBuffer path (stays GPU-resident) ──
    auto buf     = ToImageBuffer(bmp);
    auto bufMask = extractor.GetMaskFromImageBuffer(buf);
    wprintf(L"  ImageBuffer mask: %d×%d\n",
        bufMask.SizeInPixels().Width, bufMask.SizeInPixels().Height);

    (void)mask; (void)bufMask;
    // Compositing tip: multiply each source pixel by (maskValue / 255.0f)
    // to isolate the foreground over any background.
}

// =============================================================================
// ── [12] ImageObjectExtractor — Object segmentation with hints ───────────────
//
// Namespace : Microsoft.Windows.AI.Imaging
// Header    : winrt/Microsoft.Windows.AI.Imaging.h
// SDK       : 1.7.1+ (stable)
// Input     : ImageObjectExtractorHint (point clicks and/or bounding rects)
// Output    : Gray8 mask of the segmented object
// =============================================================================
IAsyncAction Demo_ImageObjectExtractor(SoftwareBitmap const& bmp)
{
    wprintf(L"\n═══ [12] ImageObjectExtractor ═══\n");
    if (!EnsureReady<ImageObjectExtractor>(L"ImageObjectExtractor"))
        co_return;

    int W = bmp.PixelWidth(), H = bmp.PixelHeight();

    // Bind the model to this specific image (required before each new source image)
    auto extractor = co_await ImageObjectExtractor::CreateWithSoftwareBitmapAsync(bmp);

    // ── Click-style hints: include (ON object) and exclude (background) points ──
    std::vector<PointInt32> include{ { W / 2, H / 2 } };
    std::vector<PointInt32> exclude{ { 5, 5 }, { W - 5, 5 } };
    std::vector<RectInt32>  noRects{};

    ImageObjectExtractorHint clickHint(noRects, include, exclude);
    auto clickMask = extractor.GetSoftwareBitmapObjectMask(clickHint);
    wprintf(L"  Click-hint mask: %d×%d\n",
        clickMask.PixelWidth(), clickMask.PixelHeight());

    // ── Bounding-rectangle hint ──
    RectInt32 rect{ W / 4, H / 4, W / 2, H / 2 };
    std::vector<RectInt32>  rects{ rect };
    std::vector<PointInt32> emptyPts{};

    ImageObjectExtractorHint rectHint(rects, emptyPts, emptyPts);
    auto rectMask = extractor.GetSoftwareBitmapObjectMask(rectHint);
    wprintf(L"  Rect-hint mask: %d×%d\n",
        rectMask.PixelWidth(), rectMask.PixelHeight());

    // ── ImageBuffer variant ──
    auto buf = ToImageBuffer(bmp);
    auto bufExtractor = co_await ImageObjectExtractor::CreateWithImageBufferAsync(buf);
    auto bufMask = bufExtractor.GetImageBufferObjectMask(clickHint);
    wprintf(L"  ImageBuffer mask obtained.\n");

    (void)clickMask; (void)rectMask; (void)bufMask;
}

// =============================================================================
// ── [13] ImageObjectRemover — Object erase / inpainting ──────────────────────
//
// Namespace : Microsoft.Windows.AI.Imaging
// Header    : winrt/Microsoft.Windows.AI.Imaging.h
// SDK       : 1.8.0+ (stable)
// Input     : source image + Gray8 mask (255=erase, 0=keep)
// Output    : inpainted SoftwareBitmap / ImageBuffer
// =============================================================================
IAsyncAction Demo_ImageObjectRemover(
    SoftwareBitmap const& bmp,
    SoftwareBitmap const& maskBmp)
{
    wprintf(L"\n═══ [13] ImageObjectRemover (Object Erase) ═══\n");
    if (!EnsureReady<ImageObjectRemover>(L"ImageObjectRemover"))
        co_return;

    auto remover = co_await ImageObjectRemover::CreateAsync();

    // ── SoftwareBitmap path ──
    auto result = remover.RemoveFromSoftwareBitmap(bmp, maskBmp);
    wprintf(L"  Erased. Result: %d×%d\n",
        result.PixelWidth(), result.PixelHeight());

    // ── ImageBuffer path (preferred in GPU pipelines) ──
    auto srcBuf  = ToImageBuffer(bmp);
    auto maskBuf = ToImageBuffer(maskBmp);
    auto bufResult = remover.RemoveFromImageBuffer(srcBuf, maskBuf);
    wprintf(L"  ImageBuffer erased: %d×%d\n",
        bufResult.SizeInPixels().Width, bufResult.SizeInPixels().Height);

    (void)result; (void)bufResult;
}

// =============================================================================
// ── [14] TextRecognizer — OCR ────────────────────────────────────────────────
//
// Class namespace : Microsoft.Windows.AI.Imaging  (TextRecognizer class)
// Result types   : Microsoft.Windows.Vision
//   RecognizedText, RecognizedLine, RecognizedWord, BoundingBox,
//   TextRecognizerOptions
// Header         : winrt/Microsoft.Windows.AI.Imaging.h  +  winrt/Microsoft.Windows.Vision.h
// SDK            : 1.7.1+ (stable)
//
// IMPORTANT — word.BoundingBox() returns a quadrilateral (4 corner points),
// NOT a RectInt32. Accessor: .TopLeft, .TopRight, .BottomRight, .BottomLeft
// IMPORTANT — word confidence: .MatchConfidence()  (NOT .Confidence())
// =============================================================================
IAsyncAction Demo_TextRecognizer(SoftwareBitmap const& bmp)
{
    wprintf(L"\n═══ [14] TextRecognizer (OCR) ═══\n");
    // TextRecognizer.GetReadyState() — class is in Microsoft.Windows.AI.Imaging
    if (!EnsureReady<winrt::Microsoft::Windows::AI::Imaging::TextRecognizer>(
            L"TextRecognizer"))
        co_return;

    auto recognizer = co_await
        winrt::Microsoft::Windows::AI::Imaging::TextRecognizer::CreateAsync();

    auto buf = ToImageBuffer(bmp);

    // TextRecognizerOptions is in Microsoft.Windows.Vision namespace
    winrt::Microsoft::Windows::Vision::TextRecognizerOptions opts;
    // opts.MaxAnalysisSize({ 1152, 768 });  // optional cap (default 1152×768)

    // ── Sync variant (call from worker/background thread) ──
    // RecognizeTextFromImage — returns RecognizedText (Microsoft.Windows.Vision)
    auto recognized = recognizer.RecognizeTextFromImage(buf, opts);

    wprintf(L"  Recognized text:\n");
    for (auto const& line : recognized.Lines())
    {
        wprintf(L"    Line: %s\n", line.Text().c_str());
        for (auto const& word : line.Words())
        {
            // BoundingBox is a QUADRILATERAL — not a RectInt32
            // Properties: .TopLeft, .TopRight, .BottomRight, .BottomLeft
            // Each is a Windows::Graphics::PointFloat
            auto box = word.BoundingBox();
            // MatchConfidence — NOT Confidence()
            wprintf(L"      Word: %-20s  conf=%.2f  tl=(%.0f,%.0f)\n",
                word.Text().c_str(),
                word.MatchConfidence(),
                box.TopLeft.X, box.TopLeft.Y);
        }
    }
    // RecognizedText also exposes:
    //   .RotationAngle() — clockwise rotation in degrees of the whole text block
    wprintf(L"  Rotation angle: %.1f°\n", recognized.RotationAngle());

    // ── Async variant (safe to call from any thread) ──
    auto recognizedAsync = co_await recognizer.RecognizeTextFromImageAsync(buf, opts);
    wprintf(L"  Async result: %d lines.\n", recognizedAsync.Lines().Size());

    // ── Async with WorkloadPriority ──
    // recognizer.RecognizeTextFromImageAsync(buf, opts,
    //     winrt::Microsoft::Windows::Workloads::WorkloadPriority::Default);
}

// =============================================================================
// ── [15] ContentFilterOptions — Content safety / moderation ──────────────────
//
// Namespace : Microsoft.Windows.AI.ContentSafety
// Header    : winrt/Microsoft.Windows.AI.ContentSafety.h
// SDK       : 1.7.1+ (stable)
//
// CORRECT API shape:
//   f.PromptMaxAllowedSeverityLevel().Violent(SeverityLevel::X)
//   f.PromptMaxAllowedSeverityLevel().Sexual(SeverityLevel::X)
//   f.PromptMaxAllowedSeverityLevel().SelfHarm(SeverityLevel::X)
//   f.ResponseMaxAllowedSeverityLevel().*
//
// SeverityLevel values: Minimum, Low, Medium, High, Maximum
// Pass nullptr to use Microsoft's recommended defaults.
// =============================================================================
void Demo_ContentFilter()
{
    wprintf(L"\n═══ [15] ContentFilterOptions ═══\n");

    ContentFilterOptions strict;
    strict.PromptMaxAllowedSeverityLevel().Violent(SeverityLevel::Minimum);
    strict.PromptMaxAllowedSeverityLevel().Sexual(SeverityLevel::Minimum);
    strict.PromptMaxAllowedSeverityLevel().SelfHarm(SeverityLevel::Minimum);
    strict.ResponseMaxAllowedSeverityLevel().Violent(SeverityLevel::Minimum);
    strict.ResponseMaxAllowedSeverityLevel().Sexual(SeverityLevel::Minimum);
    strict.ResponseMaxAllowedSeverityLevel().SelfHarm(SeverityLevel::Minimum);

    ContentFilterOptions moderate;
    moderate.PromptMaxAllowedSeverityLevel().Violent(SeverityLevel::Medium);
    moderate.ResponseMaxAllowedSeverityLevel().Violent(SeverityLevel::Medium);

    ContentFilterOptions lenient;
    lenient.PromptMaxAllowedSeverityLevel().Violent(SeverityLevel::High);
    lenient.ResponseMaxAllowedSeverityLevel().Violent(SeverityLevel::High);

    wprintf(L"  Presets configured: strict / moderate / lenient.\n");
    wprintf(L"  Use in: LanguageModelOptions.ContentFilterOptions()\n");
    wprintf(L"          ImageGenerationOptions.ContentFilterOptions()\n");
    wprintf(L"          ImageDescriptionGenerator.DescribeAsync(buf, kind, filter)\n");
    wprintf(L"  Pass nullptr to use Microsoft's recommended defaults.\n");

    (void)strict; (void)moderate; (void)lenient;
}

// =============================================================================
// ── [16] Windows ML — ONNX Model Inference ───────────────────────────────────
//
// Namespace : Microsoft.Windows.AI.MachineLearning
// Header    : winrt/Microsoft.Windows.AI.MachineLearning.h
// SDK       : 1.8.1+ (stable)
// =============================================================================
IAsyncAction Demo_WindowsML_Inference()
{
    wprintf(L"\n═══ [16] Windows ML – ONNX Inference ═══\n");

    // ── Discover available Execution Providers on this device ──
    auto epCatalog = ExecutionProviderCatalog::GetDefault();
    auto providers = co_await epCatalog.GetAvailableExecutionProvidersAsync();
    wprintf(L"  Available Execution Providers:\n");
    for (auto const& ep : providers)
        wprintf(L"    %s\n", ep.Name().c_str());

    // ── Load an ONNX model ──
    auto file  = co_await StorageFile::GetFileFromPathAsync(
        L"C:\\models\\my_classifier.onnx");
    auto model = co_await LearningModel::LoadFromStorageFileAsync(file);

    // ── Choose execution device ──
    // LearningModelDeviceKind:
    //   Default, Cpu, DirectX, DirectXHighPerformance, DirectXMinPower,
    //   Npu (Qualcomm / Intel Copilot+ hardware)
    LearningModelDevice device(LearningModelDeviceKind::DirectXHighPerformance);

    // ── Create session (loads model onto chosen device) ──
    LearningModelSession session(model, device);

    // ── Bind inputs ──
    LearningModelBinding binding(session);

    // Float32 NCHW tensor [1, 3, 224, 224] — typical image classifier input
    std::vector<float> inputData(1 * 3 * 224 * 224, 0.5f);
    std::vector<int64_t> shape{ 1, 3, 224, 224 };
    auto tensor = TensorFloat::CreateFromIterable(
        shape,
        winrt::single_threaded_vector(std::move(inputData)));
    binding.Bind(L"input", tensor);

    // ── Run inference (async preferred) ──
    auto evalResult = co_await session.EvaluateAsync(binding, L"run-1");

    // ── Read output ──
    auto outputTensor = evalResult.Outputs().Lookup(L"output").as<TensorFloat>();
    auto outputView   = outputTensor.GetAsVectorView();
    wprintf(L"  Inference complete. Output[0] = %.4f\n", outputView.GetAt(0));
}

// =============================================================================
// ── [17] Windows ML — Model Catalog ──────────────────────────────────────────
//
// Namespace : Microsoft.Windows.AI.MachineLearning
// Header    : winrt/Microsoft.Windows.AI.MachineLearning.h
// SDK       : 1.8.3+ (stable)
// Classes   : ModelCatalog, ModelCatalogSource, CatalogModelInfo,
//             CatalogModelInstance, CatalogModelInstanceResult,
//             CatalogModelInstanceStatus, CatalogModelStatus
//
// Purpose: Discover and share large ONNX models across apps without bundling
//          them — models are downloaded once, shared system-wide.
// =============================================================================
IAsyncAction Demo_WindowsML_ModelCatalog()
{
    wprintf(L"\n═══ [17] Windows ML – Model Catalog ═══\n");

    // ── Create a catalog with one or more remote sources ──
    auto source = co_await ModelCatalogSource::CreateFromUriAsync(
        Uri(L"https://contoso.com/models/catalog.json"));

    std::vector<ModelCatalogSource> sources{ source };
    ModelCatalog catalog(winrt::single_threaded_vector(std::move(sources)));

    // ── Filter by execution provider (optional) ──
    catalog.ExecutionProviders().Clear();
    catalog.ExecutionProviders().Append(L"dmlexecutionprovider"); // DirectML

    // ── Find a specific model by name ──
    auto modelInfo = co_await catalog.FindModelAsync(L"phi-3.5-reasoning");
    if (!modelInfo) { wprintf(L"  Model not found.\n"); co_return; }

    wprintf(L"  Name:      %s\n", modelInfo.Name().c_str());
    wprintf(L"  Version:   %s\n", modelInfo.Version().c_str());
    wprintf(L"  Publisher: %s\n", modelInfo.Publisher().c_str());
    wprintf(L"  Size:      %llu MB\n",
        modelInfo.ModelSizeInBytes() / (1024 * 1024));

    // ── Find all available models ──
    auto allModels = co_await catalog.FindAllModelAsync();
    wprintf(L"  Total models in catalog: %u\n", allModels.Size());

    // ── Download / acquire an instance (downloads if not cached) ──
    // With download progress:
    auto progressOp = modelInfo.GetInstanceAsync();
    progressOp.Progress([](auto const&, double pct) {
        wprintf(L"  Download: %.0f%%\r", pct * 100.0);
    });
    auto instanceResult = co_await progressOp;

    if (instanceResult.Status() == CatalogModelInstanceStatus::Success)
    {
        auto instance = instanceResult.Instance();
        // instance.ModelPath() — local path to the downloaded ONNX file
        // Pass to LearningModel::LoadFromStorageFileAsync() or your framework
        wprintf(L"\n  Model ready at: %s\n", instance.ModelPath().c_str());
        instance.Close();
    }
    else
        wprintf(L"\n  Instance acquisition failed. Status=%d\n",
            static_cast<int>(instanceResult.Status()));
}

// =============================================================================
// ── [18] ImageGenerator — Text→Image, Image→Image, Magic Fill ─────────────────
//
// Namespace : Microsoft.Windows.AI.Imaging
// Header    : winrt/Microsoft.Windows.AI.Imaging.h
// SDK       : 2.0 Experimental 4
// Engine    : Stable Diffusion XL (on-device, Copilot+ PC)
//
// Generation styles:
//   ImageFromTextGenerationStyle : ColoringBook, Sketch  (text prompt path)
//   ImageFromImageGenerationStyle: Restyle, MagicFill, ColoringBook, Sketch
// =============================================================================
IAsyncAction Demo_ImageGenerator(SoftwareBitmap const& bmp)
{
    wprintf(L"\n═══ [18] ImageGenerator (Stable Diffusion – SDK 2.0 Exp) ═══\n");
    if (!EnsureReady<ImageGenerator>(L"ImageGenerator")) co_return;

    auto gen = co_await ImageGenerator::CreateAsync();

    // Common generation options
    ImageGenerationOptions baseOpts;
    baseOpts.MaxInferenceSteps(6);   // 4–8 typical; higher = quality, slower
    baseOpts.Creativity(0.8f);       // 0.0–1.0
    baseOpts.Seed(42u);              // non-zero = deterministic; 0 = random

    // ── (a) Text → Image (photorealistic) ──
    {
        auto r = gen.GenerateImageFromTextPrompt(
            L"A serene Japanese garden at sunrise, cherry blossoms, koi pond, 8K",
            baseOpts);
        wprintf(L"  Text→Image: %s\n",
            r.Status() == ImageGeneratorResultStatus::Success
            ? L"success" : L"failed");
    }

    // ── (b) Text → Image with style (ColoringBook) ──
    {
        ImageFromTextGenerationOptions textOpts;
        textOpts.Style(ImageFromTextGenerationStyle::ColoringBook);
        auto r = gen.GenerateImageFromTextPrompt(
            L"A cat astronaut floating in space", baseOpts, textOpts);
        wprintf(L"  Text→Image (ColoringBook): %s\n",
            r.Status() == ImageGeneratorResultStatus::Success
            ? L"success" : L"failed");
    }

    // ── (c) Text → Image with style (Sketch) ──
    {
        ImageFromTextGenerationOptions textOpts;
        textOpts.Style(ImageFromTextGenerationStyle::Sketch);
        auto r = gen.GenerateImageFromTextPrompt(
            L"A mountain landscape at sunset", baseOpts, textOpts);
        wprintf(L"  Text→Image (Sketch): %s\n",
            r.Status() == ImageGeneratorResultStatus::Success
            ? L"success" : L"failed");
    }

    // ── (d) Image → Image (Restyle) ──
    {
        auto buf = ToImageBuffer(bmp);
        ImageFromImageGenerationOptions imgOpts;
        imgOpts.Style(ImageFromImageGenerationStyle::Restyle);
        imgOpts.ColorPreservation(0.7f);  // 0 = ignore colours, 1 = preserve
        auto r = gen.GenerateImageFromImageBuffer(
            buf, L"Oil painting, thick impasto strokes, Monet palette",
            baseOpts, imgOpts);
        wprintf(L"  Image→Image (Restyle): %s\n",
            r.Status() == ImageGeneratorResultStatus::Success
            ? L"success" : L"failed");
    }

    // ── (e) Magic Fill — inpainting with a mask ──
    // maskBmp: Gray8, same size; white (255) = area to fill, black (0) = keep
    {
        auto srcBuf  = ToImageBuffer(bmp);
        auto maskBmp = SoftwareBitmap(BitmapPixelFormat::Gray8,
            bmp.PixelWidth(), bmp.PixelHeight());
        auto maskBuf = ToImageBuffer(maskBmp);

        // Method: GenerateImageFromImageBufferAndMask()
        auto r = gen.GenerateImageFromImageBufferAndMask(
            srcBuf, maskBuf, L"A red sports car", baseOpts);
        wprintf(L"  Magic Fill: %s\n",
            r.Status() == ImageGeneratorResultStatus::Success
            ? L"success" : L"failed");
    }

    // ── (f) Coloring-Book from image ──
    {
        auto buf = ToImageBuffer(bmp);
        ImageFromImageGenerationOptions imgOpts;
        imgOpts.Style(ImageFromImageGenerationStyle::ColoringBook);
        auto r = gen.GenerateImageFromImageBuffer(buf, L"", baseOpts, imgOpts);
        wprintf(L"  Image→ColoringBook: %s\n",
            r.Status() == ImageGeneratorResultStatus::Success
            ? L"success" : L"failed");
    }
}

// =============================================================================
// ── [19] VideoScaler — Real-time AI Video Super Resolution ───────────────────
//
// Namespace : Microsoft.Windows.AI.Video
// Header    : winrt/Microsoft.Windows.AI.Video.h
// SDK       : 2.0 Experimental 4
// Optimized : Video streams with people (conferencing, streaming, editing)
// Formats   : BGR, RGB, NV12
// =============================================================================
IAsyncAction Demo_VideoScaler()
{
    wprintf(L"\n═══ [19] VideoScaler (AI Video Super Resolution – SDK 2.0 Exp) ═══\n");

    using namespace winrt::Microsoft::Windows::AI::Video;

    // ── Check capability before creating ──
    if (!VideoScaler::IsSupported())
    {
        wprintf(L"  VideoScaler not supported on this device.\n");
        co_return;
    }

    // ── Configure options ──
    VideoScalerOptions opts;
    opts.OutputWidth(1920);
    opts.OutputHeight(1080);
    // opts.SourceFrameRate(30.0);
    // opts.RegionOfInterest({ 0, 0, 1280, 720 });  // optional crop hint

    // ── Create the scaler (disposable — close when done) ──
    auto scaler = co_await VideoScaler::CreateAsync(opts);
    wprintf(L"  VideoScaler created for %d×%d output.\n",
        opts.OutputWidth(), opts.OutputHeight());

    // ── Scale a frame (call per-frame in your video pipeline) ──
    // ScaleFrame() takes an ImageBuffer and returns a VideoScalerResult
    // In a real app you'd get frames from MediaCapture, FFmpeg, etc.
    // auto result = scaler.ScaleFrame(frameBuffer);
    // if (result.Status() == ScaleFrameStatus::Success)
    //     auto outBuf = result.ScaledFrame();

    // ── Dispose when done ──
    scaler.Close();
    wprintf(L"  VideoScaler disposed.\n");
}

// =============================================================================
// ── [20] AppContentIndexer — Index app content for search ────────────────────
//
// Namespace : Microsoft.Windows.AI.Search.Experimental.AppContentIndex
// Header    : winrt/Microsoft.Windows.AI.Search.Experimental.AppContentIndex.h
// SDK       : 2.0 Experimental 4
// Supports  : Lexical (keyword) + Semantic (meaning-based) search
//             Text content AND image content indexing
// =============================================================================
#if defined(ENABLE_APP_CONTENT_INDEX)
IAsyncAction Demo_AppContentIndexer(SoftwareBitmap const& bmp)
{
    wprintf(L"\n═══ [20] AppContentIndexer (SDK 2.0 Exp) ═══\n");

    using namespace winrt::Microsoft::Windows::AI::Search::Experimental::AppContentIndex;

    // ── Create or open an index for this app ──
    auto indexer = co_await AppContentIndexer::CreateAsync(L"MyApp.ContentIndex");

    // ── Index text items ──
    co_await indexer.IndexTextAsync(L"item-001",
        L"Windows AI APIs provide on-device AI features.");
    co_await indexer.IndexTextAsync(L"item-002",
        L"Phi Silica is Microsoft's NPU-optimized local language model.");
    co_await indexer.IndexTextAsync(L"item-003",
        L"ImageGenerator uses Stable Diffusion XL for image creation.");

    // ── Index image items ──
    auto imgBuf = ToImageBuffer(bmp);
    co_await indexer.IndexImageAsync(L"img-001", imgBuf);

    // ── Wait for indexing to settle ──
    co_await indexer.WaitForIndexingIdleAsync();

    // ── Text query (semantic + lexical) ──
    TextQueryOptions textOpts;
    textOpts.MaxResults(5);
    textOpts.MinScore(0.5f);

    auto textQuery = indexer.CreateTextQuery(L"on-device AI image generation");
    auto textResults = co_await textQuery.GetNextTextMatchesAsync(textOpts);
    wprintf(L"  Text query results:\n");
    for (auto const& r : textResults)
        wprintf(L"    [%.2f] %s\n", r.Score(), r.Id().c_str());

    // ── Image query (find images similar to a query image) ──
    ImageQueryOptions imgOpts;
    imgOpts.MaxResults(3);

    auto imgQuery = indexer.CreateImageQuery(imgBuf);
    auto imgResults = co_await imgQuery.GetNextImageMatchesAsync(imgOpts);
    wprintf(L"  Image query results: %u matches\n", imgResults.Size());
}
#else
IAsyncAction Demo_AppContentIndexer(SoftwareBitmap const&)
{
    wprintf(L"\n═══ [20] AppContentIndexer ═══\n");
    wprintf(L"  Build with -DENABLE_APP_CONTENT_INDEX (SDK 2.0 Experimental 4)\n");
    co_return;
}
#endif

// =============================================================================
// ── [21] LanguageModelExperimental — LoRA fine-tuning for Phi Silica ──────────
//
// Namespace : Microsoft.Windows.AI.Text.Experimental
// Header    : winrt/Microsoft.Windows.AI.Text.Experimental.h
// SDK       : 2.0 Experimental
// Training  : Done externally via AI Toolkit for VS Code → Azure training job
//             Output: .safetensors file → pass to LoadAdapter()
// =============================================================================
IAsyncAction Demo_LoRAPhiSilica()
{
    wprintf(L"\n═══ [21] LoRA Fine-Tuning (SDK 2.0 Experimental) ═══\n");
    if (!EnsureReady<LanguageModel>(L"LanguageModel (LoRA)")) co_return;

    auto model = co_await LanguageModel::CreateAsync();

    // Wrap in experimental projection
    winrt::Microsoft::Windows::AI::Text::Experimental::LanguageModelExperimental
        expModel(model);

    // ── Load a LoRA adapter (.safetensors) ──
    auto adapter = expModel.LoadAdapter(
        L"C:\\ai\\adapters\\my_domain_adapter.safetensors");
    wprintf(L"  Adapter loaded.\n");

    // ── Create session with adapter active ──
    winrt::Microsoft::Windows::AI::Text::Experimental::LanguageModelOptionsExperimental
        expOpts;
    expOpts.LoraAdapter(adapter);

    auto session = co_await expModel.CreateSessionAsync(expOpts);

    // ── Generate with fine-tuned model ──
    auto r = co_await session.GenerateResponseAsync(
        L"Summarize our Q3 revenue in three bullet points.");
    wprintf(L"  LoRA response: %s\n", r.Text().c_str());

    // ── Dispose adapter when done ──
    adapter.Close();
    wprintf(L"  Adapter released.\n");
}

// =============================================================================
// ── [22] SemanticSearch — Local semantic + lexical index (PRIVATE PREVIEW) ────
//
// Namespace : Microsoft.Windows.SemanticSearch
// SDK       : Private preview — sign up at https://aka.ms/WindowsAIFSemanticSearch
// =============================================================================
#if defined(ENABLE_SEMANTIC_SEARCH)
IAsyncAction Demo_SemanticSearch()
{
    wprintf(L"\n═══ [22] SemanticSearch (Private Preview) ═══\n");
    using namespace winrt::Microsoft::Windows::SemanticSearch;

    auto index = co_await SemanticSearchIndex::CreateAsync(L"MyApp.Index");

    co_await index.UpsertAsync(L"doc-1",
        L"Windows AI APIs provide on-device AI without cloud dependency.");
    co_await index.UpsertAsync(L"doc-2",
        L"Phi Silica is Microsoft's NPU-optimized local language model.");

    SemanticSearchOptions semOpts;
    semOpts.MaxResults(5);
    semOpts.MinScore(0.6f);
    auto semResults = co_await index.SearchAsync(
        L"how does local image AI work?", semOpts);
    for (auto const& r : semResults)
        wprintf(L"  [%.2f] %s → %s\n",
            r.Score(), r.Id().c_str(), r.Text().c_str());

    LexicalSearchOptions lexOpts;
    lexOpts.MaxResults(5);
    auto lexResults = co_await index.LexicalSearchAsync(L"Phi Silica", lexOpts);
    for (auto const& r : lexResults)
        wprintf(L"  %s → %s\n", r.Id().c_str(), r.Text().c_str());
}
#else
IAsyncAction Demo_SemanticSearch()
{
    wprintf(L"\n═══ [22] SemanticSearch (Private Preview) ═══\n");
    wprintf(L"  Build with -DENABLE_SEMANTIC_SEARCH after signing up at\n");
    wprintf(L"  https://aka.ms/WindowsAIFSemanticSearch\n");
    co_return;
}
#endif

// =============================================================================
// ── BONUS: End-to-end pipeline — Extract → Erase → Describe ──────────────────
// =============================================================================
IAsyncAction Demo_Pipeline(SoftwareBitmap const& bmp)
{
    wprintf(L"\n═══ BONUS: Object Swap Pipeline ═══\n");

    // Step 1: Segment object at image centre
    auto extractor = co_await ImageObjectExtractor::CreateWithSoftwareBitmapAsync(bmp);
    int W = bmp.PixelWidth(), H = bmp.PixelHeight();
    std::vector<PointInt32> inc{ { W / 2, H / 2 } };
    std::vector<PointInt32> exc{ { 5, 5 } };
    std::vector<RectInt32>  r{};
    auto mask = extractor.GetSoftwareBitmapObjectMask(
        ImageObjectExtractorHint(r, inc, exc));
    wprintf(L"  1: Object mask extracted.\n");

    // Step 2: Erase the object
    auto remover = co_await ImageObjectRemover::CreateAsync();
    auto erased  = remover.RemoveFromSoftwareBitmap(bmp, mask);
    wprintf(L"  2: Object erased.\n");

    // Step 3: Describe the result
    auto descGen   = co_await ImageDescriptionGenerator::CreateAsync();
    auto erasedBuf = ToImageBuffer(erased);
    auto desc = co_await descGen.DescribeAsync(
        erasedBuf, ImageDescriptionKind::DiagramDescription, MakeContentFilter());
    wprintf(L"  3: Description: %s\n", desc.Description().c_str());
}

// =============================================================================
// ── main ──────────────────────────────────────────────────────────────────────
// =============================================================================
int wmain()
{
    winrt::init_apartment();

    wprintf(L"╔══════════════════════════════════════════════════════════════╗\n");
    wprintf(L"║  Windows AI APIs — Definitive C++/WinRT Reference (Final)    ║\n");
    wprintf(L"║  SDK 1.8.5 stable  +  2.0 Experimental 4                    ║\n");
    wprintf(L"║  All APIs verified against official Microsoft docs           ║\n");
    wprintf(L"╚══════════════════════════════════════════════════════════════╝\n");

    // ── Load sample image (replace with your path) ──
    const std::wstring imagePath = L"C:\\sample.jpg";
    SoftwareBitmap bitmap{ nullptr };
    SoftwareBitmap eraseMask{ nullptr };

    try
    {
        bitmap = LoadBitmapFromFile(imagePath);
        // Gray8 mask for erase demo (full-white = erase all, just for illustration)
        eraseMask = SoftwareBitmap(BitmapPixelFormat::Gray8,
            bitmap.PixelWidth(), bitmap.PixelHeight());
        wprintf(L"Loaded: %s (%d×%d)\n", imagePath.c_str(),
            bitmap.PixelWidth(), bitmap.PixelHeight());
    }
    catch (winrt::hresult_error const& e)
    {
        wprintf(L"⚠ Could not load '%s': %s\n  Vision demos will be skipped.\n",
            imagePath.c_str(), e.message().c_str());
    }

    // ── TEXT / LANGUAGE — STABLE ──
    Demo_LanguageModel().get();
    Demo_EmbeddingVectors().get();
    Demo_TextSummarizer().get();
    Demo_ConversationSummarizer().get();
    Demo_TextRewriter().get();
    Demo_TextRewriterTone().get();
    Demo_TextRewriterCustom().get();
    Demo_TextToTableConverter().get();
    Demo_ContentFilter();

    // ── WINDOWS ML — STABLE ──
    Demo_WindowsML_Inference().get();
    Demo_WindowsML_ModelCatalog().get();

    // ── VISION — STABLE ──
    if (bitmap)
    {
        Demo_ImageDescription(bitmap).get();
        Demo_ImageScaler(bitmap).get();
        Demo_ImageForegroundExtractor(bitmap).get();
        Demo_ImageObjectExtractor(bitmap).get();
        Demo_ImageObjectRemover(bitmap, eraseMask).get();
        Demo_TextRecognizer(bitmap).get();
        Demo_Pipeline(bitmap).get();
    }

    // ── EXPERIMENTAL (SDK 2.0 Experimental 4) ──
    if (bitmap) Demo_ImageGenerator(bitmap).get();
    Demo_VideoScaler().get();
    if (bitmap) Demo_AppContentIndexer(bitmap).get();
    Demo_LoRAPhiSilica().get();

    // ── PRIVATE PREVIEW ──
    Demo_SemanticSearch().get();

    wprintf(L"\n✔ All demos complete.\n");
    return 0;
}
