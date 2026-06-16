kcoreaddons_add_plugin(pdfthumbnail INSTALL_NAMESPACE "kf6/thumbcreator")

target_sources(pdfthumbnail PRIVATE
    pdfcreator.cpp
)

target_link_libraries(pdfthumbnail
    KF6::KIOGui
    Poppler::Qt6
    Qt::Gui
)
