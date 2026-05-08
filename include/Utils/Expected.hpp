#pragma once

template <typename Return, typename Error>
struct Expected
{
    Return returnValue;
    Error error;
};