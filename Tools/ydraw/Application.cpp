/*
 * Copyright (c) 2025, the Ladybird developers.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "Application.h"

#include <LibCore/ArgsParser.h>

namespace YDraw {

Application::Application(Optional<ByteString> ladybird_binary_path)
    : WebView::Application(move(ladybird_binary_path))
{
}

Application::~Application() = default;

void Application::create_platform_arguments(Core::ArgsParser& args_parser)
{
    args_parser.add_option(dump_mode, "Render once and exit (no interactive loop)", "dump", 'd');
}

void Application::create_platform_options(WebView::BrowserOptions& browser_options, WebView::RequestServerOptions&, WebView::WebContentOptions& web_content_options)
{
    if (dump_mode)
        browser_options.headless_mode = WebView::HeadlessMode::YDrawDump;
    else
        browser_options.headless_mode = WebView::HeadlessMode::YDraw;

    browser_options.disable_sql_database = WebView::DisableSQLDatabase::Yes;
    web_content_options.use_ydraw = WebView::UseYDraw::Yes;
    web_content_options.paint_viewport_scrollbars = WebView::PaintViewportScrollbars::No;
}

}
