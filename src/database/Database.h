#pragma once
#include <QObject>
#include <QSqlDatabase>

class Database : public QObject {
    Q_OBJECT
public:
    Database(QObject* parent = nullptr);

    Q_INVOKABLE void init();
    bool open();

    Q_INVOKABLE int insertShoppingList(const QDate& date, const QString& name = {});
    Q_INVOKABLE void updateShoppingList(int id, const QDate& date, const QString& name);
    Q_INVOKABLE QVariantList shoppingLists();
    Q_INVOKABLE QVariantMap shoppingList(int id) const;
    Q_INVOKABLE void deleteShoppingList(int id);

    Q_INVOKABLE void insertProduct(const QString& name = {});
    Q_INVOKABLE void updateProduct(int id, const QString& name);
    Q_INVOKABLE QVariantList products();
    Q_INVOKABLE QVariantList allProducts();
    Q_INVOKABLE QVariantMap product(int id) const;
    Q_INVOKABLE void deleteProduct(int id);
    Q_INVOKABLE void archiveProduct(int id, bool on);

    Q_INVOKABLE QVariantList shoppings(int shoppingListId);
    Q_INVOKABLE void insertShoppings(int shoppingListId, const QVariantList& productIds);
    Q_INVOKABLE void deleteShopping(int id);
    Q_INVOKABLE void setShoppingAmount(int id, int amount);

    Q_INVOKABLE QVariantList templates();
    Q_INVOKABLE void insertTemplate(const QString& name);
    Q_INVOKABLE void updateTemplate(int id, const QString& name);
    Q_INVOKABLE QVariantMap templateRecord(int id);
    Q_INVOKABLE void deleteTemplate(int id);

    Q_INVOKABLE QVariantList templateProducts(int templateId);
    Q_INVOKABLE void insertTemplateProducts(int templateId, const QVariantList& productIds);
    Q_INVOKABLE void deleteTemplateProduct(int id);

    Q_INVOKABLE QString exportFile();
    Q_INVOKABLE bool importFile(const QString& filePath);

    Q_INVOKABLE QString lastErrorCode() const;

    const QSqlDatabase& db() const { return m_db; }
    QSqlQuery exec(const QString& sql, const QVariantMap& params = {}) const;

private:
    QVariantMap queryToMap(QSqlQuery* query) const;
    QVariantList queryToList(QSqlQuery* query) const;

    QSqlDatabase m_db;
    QString m_dbPath;
    mutable QString m_lastErrorCode;
};
