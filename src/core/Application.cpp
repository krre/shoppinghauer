#include "Application.h"
#include <QTranslator>

Application::Application(int& argc, char* argv[]) : QGuiApplication(argc, argv) {
    setApplicationName(Name);
    setOrganizationName(Organization);
    setApplicationVersion(Version);

    installTranslators();
}

void Application::installTranslators() {
    auto appTranslator = new QTranslator(this);

    if (appTranslator->load(QLocale(), PROJECT_NAME, "_", ":/i18n")) {
        installTranslator(appTranslator);
    }
}
