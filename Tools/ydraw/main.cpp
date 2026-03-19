/*
 * Copyright (c) 2025, the Ladybird developers.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "Application.h"

ErrorOr<int> ladybird_main(Main::Arguments arguments)
{
#if defined(LADYBIRD_BINARY_PATH)
    auto app = TRY(YDraw::Application::create(arguments, LADYBIRD_BINARY_PATH));
#else
    auto app = TRY(YDraw::Application::create(arguments, OptionalNone {}));
#endif

    return app->execute();
}
