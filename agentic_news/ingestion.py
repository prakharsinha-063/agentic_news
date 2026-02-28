import os
from langchain_community.document_loaders import PyPDFDirectoryLoader
from langchain_text_splitters import RecursiveCharacterTextSplitter
from langchain_community.embeddings import OllamaEmbeddings
from langchain_community.vectorstores import Chroma

DOCS_DIR = os.path.join(os.path.dirname(__file__), ".data", "pdfs")
VECTOR_DB_DIR = os.path.join(os.path.dirname(__file__), ".data", "vector_db")

def ingest_documents():
    if not os.path.exists(DOCS_DIR):
        print(f"Data directory {DOCS_DIR} does not exist. Creating it.")
        os.makedirs(DOCS_DIR)
        print("Please add PDF files to the directory and run ingestion again.")
        return
        
    loader = PyPDFDirectoryLoader(DOCS_DIR)
    docs = loader.load()
    if not docs:
        print("No documents found to ingest.")
        return

    text_splitter = RecursiveCharacterTextSplitter(chunk_size=1000, chunk_overlap=200)
    splits = text_splitter.split_documents(docs)

    print(f"Ingesting {len(splits)} chunks into Chroma DB...")
    
    try:
        embeddings = OllamaEmbeddings(model="nomic-embed-text")
        vector_store = Chroma(
            collection_name="policy_docs",
            embedding_function=embeddings,
            persist_directory=VECTOR_DB_DIR
        )
        vector_store.add_documents(documents=splits)
        print("Ingestion completed successfully.")
    except Exception as e:
        print(f"Error connecting to Ollama or ChromaDB: {e}")

if __name__ == "__main__":
    ingest_documents()
