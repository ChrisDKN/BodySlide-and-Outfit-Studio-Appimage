/*
BodySlide and Outfit Studio
See the included LICENSE file
*/

#pragma once

class wxChoice;

namespace GtkChoiceUtil {

#ifndef BSOS_HAVE_GTK3

inline void BindSearchablePopup(wxChoice*) {}

#else

// Use a searchable dialog for wxChoice lists that can exceed GTK's popup size limit.
void BindSearchablePopup(wxChoice* choice);

#endif

} // namespace GtkChoiceUtil
