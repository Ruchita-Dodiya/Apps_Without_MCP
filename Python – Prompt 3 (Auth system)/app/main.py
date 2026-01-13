"""Main FastAPI application for authentication service."""
from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
from fastapi.exceptions import RequestValidationError
from starlette.exceptions import HTTPException as StarletteHTTPException
from app.config import settings
from app.utils.logger import logger
from app.models.database import Base, engine
from app.exceptions import (
    validation_exception_handler,
    http_exception_handler,
    general_exception_handler
)
from app.routes import auth, rbac

# Create database tables
Base.metadata.create_all(bind=engine)

# Create FastAPI app
app = FastAPI(
    title=settings.APP_NAME,
    version=settings.APP_VERSION,
    debug=settings.DEBUG,
    description="JWT-based authentication system with role-based access control"
)

# Add CORS middleware
app.add_middleware(
    CORSMiddleware,
    allow_origins=settings.CORS_ORIGINS,
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Add exception handlers
app.add_exception_handler(RequestValidationError, validation_exception_handler)
app.add_exception_handler(StarletteHTTPException, http_exception_handler)
app.add_exception_handler(Exception, general_exception_handler)

# Include routers
app.include_router(auth.router)
app.include_router(rbac.router)


@app.on_event("startup")
async def startup_event():
    """Log application startup and create default roles/permissions."""
    logger.info(f"Starting {settings.APP_NAME} v{settings.APP_VERSION}")
    logger.info(f"JWT Algorithm: {settings.ALGORITHM}")
    logger.info(f"Access Token Expiry: {settings.ACCESS_TOKEN_EXPIRE_MINUTES} minutes")
    logger.info(f"Refresh Token Expiry: {settings.REFRESH_TOKEN_EXPIRE_DAYS} days")
    
    # Create default roles and permissions
    from sqlalchemy.orm import Session
    from app.models.database import SessionLocal
    from app.models.role import Role, Permission
    from app.services.rbac_service import RBACService
    
    db = SessionLocal()
    try:
        # Check if default data already exists
        admin_role = db.query(Role).filter(Role.name == "admin").first()
        if not admin_role:
            logger.info("Creating default roles and permissions...")
            
            # Create permissions
            permissions = [
                RBACService.create_permission(db, "users:create", "users", "create", "Create users"),
                RBACService.create_permission(db, "users:read", "users", "read", "Read users"),
                RBACService.create_permission(db, "users:update", "users", "update", "Update users"),
                RBACService.create_permission(db, "users:delete", "users", "delete", "Delete users"),
                RBACService.create_permission(db, "roles:create", "roles", "create", "Create roles"),
                RBACService.create_permission(db, "roles:read", "roles", "read", "Read roles"),
                RBACService.create_permission(db, "roles:update", "roles", "update", "Update roles"),
                RBACService.create_permission(db, "roles:delete", "roles", "delete", "Delete roles"),
                RBACService.create_permission(db, "permissions:create", "permissions", "create", "Create permissions"),
                RBACService.create_permission(db, "permissions:read", "permissions", "read", "Read permissions"),
            ]
            
            # Create admin role with all permissions
            admin_permission_ids = [p.id for p in permissions]
            admin_role = RBACService.create_role(
                db,
                "admin",
                "Administrator with full access",
                admin_permission_ids
            )
            
            # Create user role with limited permissions
            user_permission_ids = [p.id for p in permissions if p.action == "read"]
            RBACService.create_role(
                db,
                "user",
                "Regular user with read access",
                user_permission_ids
            )
            
            logger.info("Default roles and permissions created successfully")
    except Exception as e:
        logger.warning(f"Could not create default roles/permissions: {str(e)}")
    finally:
        db.close()


@app.on_event("shutdown")
async def shutdown_event():
    """Log application shutdown."""
    logger.info(f"Shutting down {settings.APP_NAME}")


@app.get("/", tags=["root"])
async def root():
    """Root endpoint."""
    return {
        "message": f"Welcome to {settings.APP_NAME}",
        "version": settings.APP_VERSION,
        "docs": "/docs",
        "endpoints": {
            "auth": {
                "register": "POST /auth/register",
                "login": "POST /auth/login",
                "refresh": "POST /auth/refresh",
                "me": "GET /auth/me"
            },
            "rbac": {
                "create_role": "POST /rbac/roles",
                "list_roles": "GET /rbac/roles",
                "create_permission": "POST /rbac/permissions",
                "list_permissions": "GET /rbac/permissions",
                "assign_roles": "POST /rbac/users/{user_id}/roles",
                "get_user_permissions": "GET /rbac/users/{user_id}/permissions"
            }
        }
    }


@app.get("/health", tags=["health"])
async def health_check():
    """Health check endpoint."""
    return {"status": "healthy"}
