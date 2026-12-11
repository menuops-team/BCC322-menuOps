#ifndef MENUOPS_RESOURCES_PAGE_H
#define MENUOPS_RESOURCES_PAGE_H

#include <QWidget>

class IResourceCatalog;
class IResourceQueries;
class QStandardItemModel;

class ResourcesPage final : public QWidget {
public:
    ResourcesPage(IResourceCatalog& catalog, IResourceQueries& queries,
                  QWidget* parent = nullptr);

    void refresh();

private:
    IResourceCatalog& catalog_;
    IResourceQueries& queries_;
    QStandardItemModel* model_;
};

#endif
